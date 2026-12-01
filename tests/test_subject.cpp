#include <gtest/gtest.h>
#include <stdexcept>
#include "models/Subject.h"

TEST(SubjectTest, CreateSubject)
{
    Subject subject(1, "OOP");

    EXPECT_EQ(subject.getId(), 1);
    EXPECT_EQ(subject.getName(), "OOP");
}

TEST(SubjectTest, ChangeName)
{
    Subject subject(1, "OOP");

    subject.setName("Databases");

    EXPECT_EQ(subject.getName(), "Databases");
}

TEST(SubjectTest, InvalidId)
{
    EXPECT_THROW(Subject(0, "OOP"),
                 std::invalid_argument);

    EXPECT_THROW(Subject(-1, "OOP"),
                 std::invalid_argument);
}

TEST(SubjectTest, EmptyName)
{
    EXPECT_THROW(Subject(1, ""),
                 std::invalid_argument);

    EXPECT_THROW(Subject(1, "   "),
                 std::invalid_argument);
}

TEST(SubjectTest, KeepOldName)
{
    Subject subject(1, "OOP");

    EXPECT_THROW(subject.setName(""),
                 std::invalid_argument);

    EXPECT_EQ(subject.getName(), "OOP");
}