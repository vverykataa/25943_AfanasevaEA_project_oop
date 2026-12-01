#include <gtest/gtest.h>
#include <stdexcept>
#include "models/Lesson.h"

TEST(LessonTest, CreateLesson)
{
    Lesson lesson(1, "2026-12-01", "09:00", 2, 3, 4);

    EXPECT_EQ(lesson.getId(), 1);
    EXPECT_EQ(lesson.getDate(), "2026-12-01");
    EXPECT_EQ(lesson.getTime(), "09:00");
    EXPECT_EQ(lesson.getGroupId(), 2);
    EXPECT_EQ(lesson.getSubjectId(), 3);
    EXPECT_EQ(lesson.getTeacherId(), 4);
}

TEST(LessonTest, InvalidId)
{
    EXPECT_THROW(
        Lesson(0, "2026-12-01", "09:00", 2, 3, 4),
        std::invalid_argument
    );
}

TEST(LessonTest, InvalidLinks)
{
    EXPECT_THROW(
        Lesson(1, "2026-12-01", "09:00", 0, 3, 4),
        std::invalid_argument
    );

    EXPECT_THROW(
        Lesson(1, "2026-12-01", "09:00", 2, 0, 4),
        std::invalid_argument
    );

    EXPECT_THROW(
        Lesson(1, "2026-12-01", "09:00", 2, 3, 0),
        std::invalid_argument
    );
}

TEST(LessonTest, InvalidDateFormat)
{
    EXPECT_THROW(
        Lesson(1, "01.12.2026", "09:00", 2, 3, 4),
        std::invalid_argument
    );

    EXPECT_THROW(
        Lesson(1, "2026-AA-01", "09:00", 2, 3, 4),
        std::invalid_argument
    );
}

TEST(LessonTest, InvalidDate)
{
    EXPECT_THROW(
        Lesson(1, "2026-02-30", "09:00", 2, 3, 4),
        std::invalid_argument
    );

    EXPECT_THROW(
        Lesson(1, "2026-13-01", "09:00", 2, 3, 4),
        std::invalid_argument
    );
}

TEST(LessonTest, LeapYear)
{
    EXPECT_NO_THROW(
        Lesson(1, "2024-02-29", "09:00", 2, 3, 4)
    );

    EXPECT_THROW(
        Lesson(1, "2026-02-29", "09:00", 2, 3, 4),
        std::invalid_argument
    );
}

TEST(LessonTest, InvalidTimeFormat)
{
    EXPECT_THROW(
        Lesson(1, "2026-12-01", "9:00", 2, 3, 4),
        std::invalid_argument
    );

    EXPECT_THROW(
        Lesson(1, "2026-12-01", "AA:00", 2, 3, 4),
        std::invalid_argument
    );
}

TEST(LessonTest, InvalidTime)
{
    EXPECT_THROW(
        Lesson(1, "2026-12-01", "24:00", 2, 3, 4),
        std::invalid_argument
    );

    EXPECT_THROW(
        Lesson(1, "2026-12-01", "09:60", 2, 3, 4),
        std::invalid_argument
    );
}