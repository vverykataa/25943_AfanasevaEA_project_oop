#include <gtest/gtest.h>
#include <stdexcept>
#include "services/StatisticsService.h"
#include "services/AttendanceService.h"
#include "repositories/InMemoryRepository.h"

class StatisticsTest : public ::testing::Test
{
protected:
    InMemoryRepository repository;
    AttendanceService service{repository};
    StatisticsService statistics{repository};

    void SetUp() override
    {
        service.addGroup(Group(1, "25943"));
        service.addGroup(Group(2, "25944"));
        service.addGroup(Group(3, "25945"));

        service.addStudent(Student(1, "Ivan", 1));
        service.addStudent(Student(2, "Anna", 1));
        service.addStudent(Student(3, "Alex", 2));

        service.addTeacher(
            Teacher(1, "Petr", "Math")
        );

        service.addSubject(Subject(1, "OOP"));
        service.addSubject(Subject(2, "Math"));
        service.addSubject(Subject(3, "Physics"));

        service.addLesson(
            Lesson(1, "2026-12-01", "09:00", 1, 1, 1)
        );

        service.addLesson(
            Lesson(2, "2026-12-02", "10:00", 1, 2, 1)
        );

        service.addLesson(
            Lesson(3, "2026-12-02", "12:00", 2, 1, 1)
        );

        service.markAttendance(
            1, 1, AttendanceStatus::Present
        );

        service.markAttendance(
            2, 1, AttendanceStatus::Absent
        );

        service.markAttendance(
            1, 2, AttendanceStatus::Late
        );

        service.markAttendance(
            2, 2, AttendanceStatus::Excused
        );
    }
};

TEST_F(StatisticsTest, StudentStats)
{
    auto stats = statistics.getStudentStats(1);

    EXPECT_EQ(stats.present, 1);
    EXPECT_EQ(stats.late, 1);
    EXPECT_EQ(stats.absent, 0);
    EXPECT_EQ(stats.getTotal(), 2);

    ASSERT_TRUE(stats.getRate().has_value());

    EXPECT_DOUBLE_EQ(stats.getRate().value(), 100.0);
}

TEST_F(StatisticsTest, AbsentStudent)
{
    auto stats = statistics.getStudentStats(2);

    EXPECT_EQ(stats.absent, 1);
    EXPECT_EQ(stats.excused, 1);

    ASSERT_TRUE(stats.getRate().has_value());

    EXPECT_DOUBLE_EQ(stats.getRate().value(), 0.0);
}

TEST_F(StatisticsTest, GroupStats)
{
    auto stats = statistics.getGroupStats(1);

    EXPECT_EQ(stats.present, 1);
    EXPECT_EQ(stats.absent, 1);
    EXPECT_EQ(stats.late, 1);
    EXPECT_EQ(stats.excused, 1);
    EXPECT_EQ(stats.getTotal(), 4);

    ASSERT_TRUE(stats.getRate().has_value());

    EXPECT_NEAR(stats.getRate().value(), 66.67, 0.01);
}

TEST_F(StatisticsTest, SubjectStats)
{
    auto stats = statistics.getSubjectStats(1);

    EXPECT_EQ(stats.present, 1);
    EXPECT_EQ(stats.absent, 1);
    EXPECT_EQ(stats.notMarked, 1);
    EXPECT_EQ(stats.getTotal(), 3);

    ASSERT_TRUE(stats.getRate().has_value());

    EXPECT_DOUBLE_EQ(stats.getRate().value(), 50.0);
}

TEST_F(StatisticsTest, LessonStats)
{
    auto stats = statistics.getLessonStats(1);

    EXPECT_EQ(stats.present, 1);
    EXPECT_EQ(stats.absent, 1);
    EXPECT_EQ(stats.getTotal(), 2);

    ASSERT_TRUE(stats.getRate().has_value());

    EXPECT_DOUBLE_EQ(stats.getRate().value(), 50.0);
}

TEST_F(StatisticsTest, NotMarked)
{
    auto stats = statistics.getStudentStats(3);

    EXPECT_EQ(stats.notMarked, 1);
    EXPECT_EQ(stats.getTotal(), 1);

    EXPECT_FALSE(stats.getRate().has_value());
}

TEST_F(StatisticsTest, EmptyGroup)
{
    auto stats = statistics.getGroupStats(3);

    EXPECT_EQ(stats.getTotal(), 0);
    EXPECT_FALSE(stats.getRate().has_value());
}

TEST_F(StatisticsTest, EmptySubject)
{
    auto stats = statistics.getSubjectStats(3);

    EXPECT_EQ(stats.getTotal(), 0);
    EXPECT_FALSE(stats.getRate().has_value());
}

TEST_F(StatisticsTest, MissingData)
{
    EXPECT_THROW(
        statistics.getStudentStats(100),
        std::invalid_argument
    );

    EXPECT_THROW(
        statistics.getGroupStats(100),
        std::invalid_argument
    );

    EXPECT_THROW(
        statistics.getSubjectStats(100),
        std::invalid_argument
    );

    EXPECT_THROW(
        statistics.getLessonStats(100),
        std::invalid_argument
    );
}

TEST(AttendanceStatsTest, OnlyExcused)
{
    AttendanceStats stats;

    stats.add(AttendanceStatus::Excused);
    stats.add(AttendanceStatus::NotMarked);

    EXPECT_EQ(stats.getTotal(), 2);
    EXPECT_FALSE(stats.getRate().has_value());
}

TEST(AttendanceStatsTest, InvalidStatus)
{
    AttendanceStats stats;

    EXPECT_THROW(
        stats.add(static_cast<AttendanceStatus>(100)),
        std::invalid_argument
    );

    EXPECT_EQ(stats.getTotal(), 0);
}

TEST_F(StatisticsTest, ChangeStatus)
{
    service.markAttendance(
        2, 1, AttendanceStatus::Present
    );

    auto stats = statistics.getGroupStats(1);

    EXPECT_EQ(stats.present, 2);
    EXPECT_EQ(stats.absent, 0);
    EXPECT_EQ(stats.getTotal(), 4);

    ASSERT_TRUE(stats.getRate().has_value());

    EXPECT_DOUBLE_EQ(stats.getRate().value(), 100.0);
}