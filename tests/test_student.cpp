#include <gtest/gtest.h>
#include <stdexcept>
#include "models/Student.h"

TEST(StudentTest, CreateStudent)
{
    Student student(1, "Ivan Ivanov", 2);

    EXPECT_EQ(student.getId(), 1);
    EXPECT_EQ(student.getName(), "Ivan Ivanov");
    EXPECT_EQ(student.getGroupId(), 2);
    EXPECT_EQ(student.getRole(), "Student");
}

TEST(StudentTest, ChangeGroup)
{
    Student student(1, "Ivan Ivanov", 2);

    student.setGroupId(3);

    EXPECT_EQ(student.getGroupId(), 3);
}

TEST(StudentTest, InvalidGroup)
{
    EXPECT_THROW(Student(1, "Ivan Ivanov", 0),
                 std::invalid_argument);

    EXPECT_THROW(Student(1, "Ivan Ivanov", -1),
                 std::invalid_argument);
}

TEST(StudentTest, KeepOldGroup)
{
    Student student(1, "Ivan Ivanov", 2);

    EXPECT_THROW(student.setGroupId(0),
                 std::invalid_argument);

    EXPECT_EQ(student.getGroupId(), 2);
}