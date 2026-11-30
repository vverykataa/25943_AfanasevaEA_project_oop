#include <gtest/gtest.h>
#include <stdexcept>
#include <type_traits>
#include "models/Person.h"
#include "models/Student.h"
#include "models/Teacher.h"

TEST(PersonTest, IsAbstract)
{
    EXPECT_TRUE(std::is_abstract_v<Person>);
}

TEST(PersonTest, HasVirtualDestructor)
{
    EXPECT_TRUE(std::has_virtual_destructor_v<Person>);
}

TEST(PersonTest, GetData)
{
    Student student(1, "Ivan Ivanov", 2);

    EXPECT_EQ(student.getId(), 1);
    EXPECT_EQ(student.getName(), "Ivan Ivanov");
}

TEST(PersonTest, ChangeName)
{
    Student student(1, "Ivan Ivanov", 2);

    student.setName("Petr Petrov");

    EXPECT_EQ(student.getName(), "Petr Petrov");
}

TEST(PersonTest, InvalidId)
{
    EXPECT_THROW(Student(0, "Ivan Ivanov", 2),
                 std::invalid_argument);

    EXPECT_THROW(Student(-1, "Ivan Ivanov", 2),
                 std::invalid_argument);
}

TEST(PersonTest, EmptyName)
{
    EXPECT_THROW(Student(1, "", 2),
                 std::invalid_argument);

    EXPECT_THROW(Student(1, "   ", 2),
                 std::invalid_argument);
}

TEST(PersonTest, KeepOldName)
{
    Student student(1, "Ivan Ivanov", 2);

    EXPECT_THROW(student.setName(""),
                 std::invalid_argument);

    EXPECT_EQ(student.getName(), "Ivan Ivanov");
}

TEST(PersonTest, GetRole)
{
    Student student(1, "Ivan Ivanov", 2);
    Teacher teacher(2, "Petr Petrov", "Math");

    Person &first = student;
    Person &second = teacher;

    EXPECT_EQ(first.getRole(), "Student");
    EXPECT_EQ(second.getRole(), "Teacher");
}