#include <gtest/gtest.h>
#include <sstream>
#include <fstream>
#include <filesystem>
#include <iterator>
#include <stdexcept>
#include <type_traits>
#include <QTemporaryDir>
#include "services/CsvReportGenerator.h"

TEST(ReportTest, IsAbstract)
{
    EXPECT_TRUE(
        std::is_abstract_v<ReportGenerator>
    );
}

TEST(ReportTest, EmptyReport)
{
    CsvReportGenerator generator;
    std::ostringstream out;

    generator.write(out, {});

    EXPECT_EQ(
        out.str(),
        "Name,Present,Absent,Late,"
        "Excused,Not marked,Total,Rate (%)\n"
    );
}

TEST(ReportTest, WriteRows)
{
    CsvReportGenerator generator;
    std::ostringstream out;

    AttendanceStats first;
    first.present = 2;
    first.absent = 1;
    first.late = 1;

    AttendanceStats second;
    second.present = 1;
    second.excused = 1;

    std::vector<ReportRow> rows = {
        {"Ivan", first},
        {"Anna", second}
    };

    ReportGenerator &report = generator;

    report.write(out, rows);

    EXPECT_EQ(
        out.str(),
        "Name,Present,Absent,Late,"
        "Excused,Not marked,Total,Rate (%)\n"
        "Ivan,2,1,1,0,0,4,75.00\n"
        "Anna,1,0,0,1,0,2,100.00\n"
    );
}

TEST(ReportTest, NoData)
{
    CsvReportGenerator generator;
    std::ostringstream out;

    AttendanceStats stats;

    stats.excused = 2;
    stats.notMarked = 3;

    generator.write(out, {{"Alex", stats}});

    EXPECT_NE(
        out.str().find("Alex,0,0,0,2,3,5,No data"),
        std::string::npos
    );
}

TEST(ReportTest, SpecialText)
{
    CsvReportGenerator generator;
    std::ostringstream out;

    AttendanceStats stats;

    generator.write(out, {
        {"Ivanov, Ivan", stats},
        {"Group \"A\"", stats},
        {"First\nSecond", stats}
    });

    EXPECT_NE(
        out.str().find("\"Ivanov, Ivan\","),
        std::string::npos
    );

    EXPECT_NE(
        out.str().find("\"Group \"\"A\"\"\","),
        std::string::npos
    );

    EXPECT_NE(
        out.str().find("\"First\nSecond\","),
        std::string::npos
    );
}

TEST(ReportTest, SaveFile)
{
    QTemporaryDir directory;

    ASSERT_TRUE(directory.isValid());

    std::string fileName =
        directory.filePath("report.csv").toStdString();

    CsvReportGenerator generator;

    AttendanceStats stats;
    stats.present = 1;

    generator.save(fileName, {{"Ivan", stats}});

    std::ifstream file(
        std::filesystem::u8path(fileName),
        std::ios::binary
    );

    ASSERT_TRUE(file.is_open());

    std::string content(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>()
    );

    EXPECT_EQ(
        content,
        "Name,Present,Absent,Late,"
        "Excused,Not marked,Total,Rate (%)\n"
        "Ivan,1,0,0,0,0,1,100.00\n"
    );
}

TEST(ReportTest, InvalidFile)
{
    QTemporaryDir directory;

    ASSERT_TRUE(directory.isValid());

    std::string fileName =
        directory.filePath("missing/report.csv")
                 .toStdString();

    CsvReportGenerator generator;

    EXPECT_THROW(
        generator.save(fileName, {}),
        std::runtime_error
    );
}

TEST(ReportTest, WriteError)
{
    CsvReportGenerator generator;
    std::ostringstream out;

    out.setstate(std::ios::badbit);

    EXPECT_THROW(
        generator.write(out, {}),
        std::runtime_error
    );
}