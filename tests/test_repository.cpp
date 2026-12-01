#include <gtest/gtest.h>
#include <stdexcept>
#include "repositories/InMemoryRepository.h"

TEST(RepositoryTest, EmptyRepository)
{
    InMemoryRepository repository;

    EXPECT_TRUE(repository.getStudents().empty());
    EXPECT_TRUE(repository.getTeachers().empty());
    EXPECT_TRUE(repository.getGroups().empty());
    EXPECT_TRUE(repository.getSubjects().empty());
    EXPECT_TRUE(repository.getLessons().empty());
    EXPECT_TRUE(repository.getAttendance().empty());
}

TEST(RepositoryTest, AddData)
{
    InMemoryRepository repository;

    IRepository &data = repository;

    data.addGroup(Group(1, "25943"));
    data.addStudent(Student(1, "Ivan Ivanov", 1));
    data.addTeacher(Teacher(1, "Petr Petrov", "Math"));
    data.addSubject(Subject(1, "OOP"));

    data.addLesson(
        Lesson(1, "2026-12-01", "09:00", 1, 1, 1)
    );

    ASSERT_EQ(data.getGroups().size(), 1);
    ASSERT_EQ(data.getStudents().size(), 1);
    ASSERT_EQ(data.getTeachers().size(), 1);
    ASSERT_EQ(data.getSubjects().size(), 1);
    ASSERT_EQ(data.getLessons().size(), 1);

    EXPECT_EQ(data.getGroups()[0].getName(), "25943");
    EXPECT_EQ(data.getStudents()[0].getName(), "Ivan Ivanov");
    EXPECT_EQ(data.getTeachers()[0].getName(), "Petr Petrov");
    EXPECT_EQ(data.getSubjects()[0].getName(), "OOP");
    EXPECT_EQ(data.getLessons()[0].getTime(), "09:00");
}

TEST(RepositoryTest, DuplicateIds)
{
    InMemoryRepository repository;

    repository.addGroup(Group(1, "25943"));
    repository.addStudent(Student(1, "Ivan Ivanov", 1));
    repository.addTeacher(Teacher(1, "Petr Petrov", "Math"));
    repository.addSubject(Subject(1, "OOP"));

    repository.addLesson(
        Lesson(1, "2026-12-01", "09:00", 1, 1, 1)
    );

    EXPECT_THROW(
        repository.addGroup(Group(1, "25944")),
        std::invalid_argument
    );

    EXPECT_THROW(
        repository.addStudent(Student(1, "Anna", 1)),
        std::invalid_argument
    );

    EXPECT_THROW(
        repository.addTeacher(Teacher(1, "Alex", "Math")),
        std::invalid_argument
    );

    EXPECT_THROW(
        repository.addSubject(Subject(1, "Physics")),
        std::invalid_argument
    );

    EXPECT_THROW(
        repository.addLesson(
            Lesson(1, "2026-12-02", "10:00", 1, 1, 1)
        ),
        std::invalid_argument
    );

    EXPECT_EQ(repository.getStudents().size(), 1);
    EXPECT_EQ(repository.getTeachers().size(), 1);
    EXPECT_EQ(repository.getGroups().size(), 1);
    EXPECT_EQ(repository.getSubjects().size(), 1);
    EXPECT_EQ(repository.getLessons().size(), 1);
}

TEST(RepositoryTest, UpdateData)
{
    InMemoryRepository repository;

    repository.addStudent(Student(1, "Ivan", 1));
    repository.addTeacher(Teacher(1, "Petr", "Math"));

    repository.updateStudent(Student(1, "Alex", 2));
    repository.updateTeacher(Teacher(1, "Petr", "Physics"));

    ASSERT_EQ(repository.getStudents().size(), 1);
    ASSERT_EQ(repository.getTeachers().size(), 1);

    EXPECT_EQ(repository.getStudents()[0].getName(), "Alex");
    EXPECT_EQ(repository.getStudents()[0].getGroupId(), 2);

    EXPECT_EQ(
        repository.getTeachers()[0].getDepartment(),
        "Physics"
    );
}

TEST(RepositoryTest, MissingUpdate)
{
    InMemoryRepository repository;

    EXPECT_THROW(
        repository.updateStudent(Student(1, "Ivan", 1)),
        std::invalid_argument
    );

    EXPECT_THROW(
        repository.updateTeacher(Teacher(1, "Petr", "Math")),
        std::invalid_argument
    );
}

TEST(RepositoryTest, RemoveData)
{
    InMemoryRepository repository;

    repository.addStudent(Student(1, "Ivan", 1));
    repository.addStudent(Student(2, "Anna", 1));
    repository.addTeacher(Teacher(1, "Petr", "Math"));

    repository.removeStudent(1);
    repository.removeTeacher(1);

    ASSERT_EQ(repository.getStudents().size(), 1);
    EXPECT_EQ(repository.getStudents()[0].getId(), 2);

    EXPECT_TRUE(repository.getTeachers().empty());
}

TEST(RepositoryTest, MissingRemove)
{
    InMemoryRepository repository;

    EXPECT_THROW(
        repository.removeStudent(1),
        std::invalid_argument
    );

    EXPECT_THROW(
        repository.removeTeacher(1),
        std::invalid_argument
    );
}

TEST(RepositoryTest, SaveAttendance)
{
    InMemoryRepository repository;

    repository.saveAttendance(
        AttendanceRecord(1, 1, AttendanceStatus::Present)
    );

    ASSERT_EQ(repository.getAttendance().size(), 1);

    EXPECT_EQ(
        repository.getAttendance()[0].getStatus(),
        AttendanceStatus::Present
    );
}

TEST(RepositoryTest, ChangeAttendance)
{
    InMemoryRepository repository;

    repository.saveAttendance(
        AttendanceRecord(1, 1, AttendanceStatus::Absent)
    );

    repository.saveAttendance(
        AttendanceRecord(1, 1, AttendanceStatus::Late)
    );

    ASSERT_EQ(repository.getAttendance().size(), 1);

    EXPECT_EQ(
        repository.getAttendance()[0].getStatus(),
        AttendanceStatus::Late
    );
}

TEST(RepositoryTest, DifferentRecords)
{
    InMemoryRepository repository;

    repository.saveAttendance(
        AttendanceRecord(1, 1, AttendanceStatus::Present)
    );

    repository.saveAttendance(
        AttendanceRecord(2, 1, AttendanceStatus::Absent)
    );

    repository.saveAttendance(
        AttendanceRecord(1, 2, AttendanceStatus::Late)
    );

    EXPECT_EQ(repository.getAttendance().size(), 3);
}

TEST(RepositoryTest, CopyData)
{
    InMemoryRepository repository;

    repository.addStudent(Student(1, "Ivan", 1));

    auto students = repository.getStudents();

    students[0].setName("Alex");

    EXPECT_EQ(students[0].getName(), "Alex");
    EXPECT_EQ(repository.getStudents()[0].getName(), "Ivan");
}