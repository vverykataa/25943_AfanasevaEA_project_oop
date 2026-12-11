#include <gtest/gtest.h>
#include <sstream>
#include <fstream>
#include <filesystem>
#include <iterator>
#include <stdexcept>
#include <QTemporaryDir>
#include "services/HtmlReportGenerator.h"

TEST(HtmlReportTest, EmptyReport)
{
    HtmlReportGenerator generator;

    std::ostringstream out;

    generator.write(out, {});

    EXPECT_NE(
        out.str().find("<table>"),
        std::string::npos
    );

    EXPECT_NE(
        out.str().find("Total rows: 0"),
        std::string::npos
    );
}

TEST(HtmlReportTest, WriteRows)
{
    HtmlReportGenerator generator;

    std::ostringstream out;

    AttendanceStats stats;

    stats.present = 2;
    stats.absent = 1;
    stats.late = 1;

    const ReportGenerator &report = generator;

    report.write(out, {{"Ivan", stats}});

    EXPECT_NE(
        out.str().find(
            "<td>Ivan</td>"
            "<td>2</td>"
            "<td>1</td>"
            "<td>1</td>"
            "<td>0</td>"
            "<td>0</td>"
            "<td>4</td>"
            "<td>75.00%</td>"
        ),
        std::string::npos
    );
}

TEST(HtmlReportTest, NoData)
{
    HtmlReportGenerator generator;

    std::ostringstream out;

    AttendanceStats stats;

    stats.notMarked = 3;

    generator.write(out, {{"Anna", stats}});

    EXPECT_NE(
        out.str().find("<td>No data</td>"),
        std::string::npos
    );
}

TEST(HtmlReportTest, SpecialText)
{
    HtmlReportGenerator generator;

    std::ostringstream out;

    AttendanceStats stats;

    generator.write(out, {
        {"A & B <C> \"D\" 'E'", stats}
    });

    EXPECT_NE(
        out.str().find(
            "<td>A &amp; B &lt;C&gt; "
            "&quot;D&quot; &#39;E&#39;</td>"
        ),
        std::string::npos
    );
}

TEST(HtmlReportTest, SaveFile)
{
    QTemporaryDir directory;

    ASSERT_TRUE(directory.isValid());

    std::string fileName =
        directory.filePath("report.html")
                 .toStdString();

    HtmlReportGenerator generator;

    AttendanceStats stats;
    stats.present = 1;

    generator.save(
        fileName,
        {{"Anna", stats}}
    );

    std::ifstream file(
        std::filesystem::u8path(fileName),
        std::ios::binary
    );

    ASSERT_TRUE(file.is_open());

    std::string content(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>()
    );

    EXPECT_NE(
        content.find("<td>Anna</td>"),
        std::string::npos
    );

    EXPECT_NE(
        content.find("100.00%"),
        std::string::npos
    );
}

TEST(HtmlReportTest, WriteError)
{
    HtmlReportGenerator generator;

    std::ostringstream out;

    out.setstate(std::ios::badbit);

    EXPECT_THROW(
        generator.write(out, {}),
        std::runtime_error
    );
}