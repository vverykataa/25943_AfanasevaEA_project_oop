#include <gtest/gtest.h>
#include <stdexcept>
#include "models/Teacher.h"

TEST(TeacherTest, CreateTeacher)
{
    Teacher teacher(1, "Petr Petrov", "Math");

    EXPECT_EQ(teacher.getId(), 1);
    EXPECT_EQ(teacher.getName(), "Petr Petrov");
    EXPECT_EQ(teacher.getDepartment(), "Math");
    EXPECT_EQ(teacher.getRole(), "Teacher");
}

TEST(TeacherTest, ChangeDepartment)
{
    Teacher teacher(1, "Petr Petrov", "Math");

    teacher.setDepartment("Physics");

    EXPECT_EQ(teacher.getDepartment(), "Physics");
}

TEST(TeacherTest, EmptyDepartment)
{
    EXPECT_THROW(Teacher(1, "Petr Petrov", ""),
                 std::invalid_argument);

    EXPECT_THROW(Teacher(1, "Petr Petrov", "   "),
                 std::invalid_argument);
}

TEST(TeacherTest, KeepOldDepartment)
{
    Teacher teacher(1, "Petr Petrov", "Math");

    EXPECT_THROW(teacher.setDepartment(""),
                 std::invalid_argument);

    EXPECT_EQ(teacher.getDepartment(), "Math");
}