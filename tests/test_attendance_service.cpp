#include <gtest/gtest.h>
#include <stdexcept>
#include "services/AttendanceService.h"
#include "repositories/InMemoryRepository.h"

class AttendanceServiceTest : public ::testing::Test
{
protected:
    InMemoryRepository repository;
    AttendanceService service{repository};

    void SetUp() override
    {
        service.addGroup(Group(1, "25943"));
        service.addGroup(Group(2, "25944"));

        service.addStudent(Student(1, "Ivan", 1));
        service.addStudent(Student(2, "Anna", 1));
        service.addStudent(Student(3, "Alex", 2));

        service.addTeacher(
            Teacher(1, "Petr", "Math")
        );

        service.addSubject(Subject(1, "OOP"));

        service.addLesson(
            Lesson(1, "2026-12-01", "09:00", 1, 1, 1)
        );
    }
};

TEST_F(AttendanceServiceTest, AddData)
{
    service.addGroup(Group(3, "25945"));
    service.addStudent(Student(4, "Maria", 3));
    service.addTeacher(Teacher(2, "John", "Physics"));
    service.addSubject(Subject(2, "Databases"));

    service.addLesson(
        Lesson(2, "2026-12-02", "10:00", 3, 2, 2)
    );

    EXPECT_EQ(repository.getGroups().size(), 3);
    EXPECT_EQ(repository.getStudents().size(), 4);
    EXPECT_EQ(repository.getTeachers().size(), 2);
    EXPECT_EQ(repository.getSubjects().size(), 2);
    EXPECT_EQ(repository.getLessons().size(), 2);
}

TEST_F(AttendanceServiceTest, MissingGroup)
{
    EXPECT_THROW(
        service.addStudent(Student(4, "Maria", 100)),
        std::invalid_argument
    );

    EXPECT_THROW(
        service.getStudentsByGroup(100),
        std::invalid_argument
    );

    EXPECT_EQ(repository.getStudents().size(), 3);
}

TEST_F(AttendanceServiceTest, MissingLessonLinks)
{
    EXPECT_THROW(
        service.addLesson(
            Lesson(2, "2026-12-01", "10:00", 100, 1, 1)
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        service.addLesson(
            Lesson(2, "2026-12-01", "10:00", 1, 100, 1)
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        service.addLesson(
            Lesson(2, "2026-12-01", "10:00", 1, 1, 100)
        ),
        std::invalid_argument
    );

    EXPECT_EQ(repository.getLessons().size(), 1);
}

TEST_F(AttendanceServiceTest, UpdateStudent)
{
    service.updateStudent(Student(1, "John", 2));

    auto students = repository.getStudents();

    EXPECT_EQ(students[0].getName(), "John");
    EXPECT_EQ(students[0].getGroupId(), 2);
}

TEST_F(AttendanceServiceTest, InvalidStudentUpdate)
{
    EXPECT_THROW(
        service.updateStudent(Student(1, "John", 100)),
        std::invalid_argument
    );

    EXPECT_THROW(
        service.updateStudent(Student(100, "John", 1)),
        std::invalid_argument
    );

    auto students = repository.getStudents();

    EXPECT_EQ(students[0].getName(), "Ivan");
    EXPECT_EQ(students[0].getGroupId(), 1);
}

TEST_F(AttendanceServiceTest, KeepStudentGroup)
{
    service.markAttendance(
        1, 1, AttendanceStatus::Present
    );

    EXPECT_THROW(
        service.updateStudent(Student(1, "Ivan", 2)),
        std::invalid_argument
    );

    EXPECT_NO_THROW(
        service.updateStudent(Student(1, "John", 1))
    );

    auto students = repository.getStudents();

    EXPECT_EQ(students[0].getName(), "John");
    EXPECT_EQ(students[0].getGroupId(), 1);
}

TEST_F(AttendanceServiceTest, UpdateTeacher)
{
    service.updateTeacher(
        Teacher(1, "John", "Physics")
    );

    auto teachers = repository.getTeachers();

    EXPECT_EQ(teachers[0].getName(), "John");
    EXPECT_EQ(teachers[0].getDepartment(), "Physics");
}

TEST_F(AttendanceServiceTest, RemoveData)
{
    service.addTeacher(Teacher(2, "John", "Math"));

    service.removeStudent(3);
    service.removeTeacher(2);

    EXPECT_EQ(repository.getStudents().size(), 2);
    EXPECT_EQ(repository.getTeachers().size(), 1);
}

TEST_F(AttendanceServiceTest, KeepStudent)
{
    service.markAttendance(
        1, 1, AttendanceStatus::Present
    );

    EXPECT_THROW(
        service.removeStudent(1),
        std::invalid_argument
    );

    EXPECT_EQ(repository.getStudents().size(), 3);
    EXPECT_EQ(repository.getAttendance().size(), 1);
}

TEST_F(AttendanceServiceTest, KeepTeacher)
{
    EXPECT_THROW(
        service.removeTeacher(1),
        std::invalid_argument
    );

    EXPECT_EQ(repository.getTeachers().size(), 1);
    EXPECT_EQ(repository.getLessons().size(), 1);
}

TEST_F(AttendanceServiceTest, MarkAttendance)
{
    service.markAttendance(
        1, 1, AttendanceStatus::Present
    );

    auto records = repository.getAttendance();

    ASSERT_EQ(records.size(), 1);

    EXPECT_EQ(records[0].getStudentId(), 1);
    EXPECT_EQ(records[0].getLessonId(), 1);
    EXPECT_EQ(records[0].getStatus(), AttendanceStatus::Present);
}

TEST_F(AttendanceServiceTest, MissingStudent)
{
    EXPECT_THROW(
        service.markAttendance(
            100, 1, AttendanceStatus::Present
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        service.getStudentAttendance(100),
        std::invalid_argument
    );

    EXPECT_TRUE(repository.getAttendance().empty());
}

TEST_F(AttendanceServiceTest, MissingLesson)
{
    EXPECT_THROW(
        service.markAttendance(
            1, 100, AttendanceStatus::Present
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        service.getLessonAttendance(100),
        std::invalid_argument
    );

    EXPECT_TRUE(repository.getAttendance().empty());
}

TEST_F(AttendanceServiceTest, WrongGroup)
{
    EXPECT_THROW(
        service.markAttendance(
            3, 1, AttendanceStatus::Present
        ),
        std::invalid_argument
    );

    EXPECT_TRUE(repository.getAttendance().empty());
}

TEST_F(AttendanceServiceTest, ChangeAttendance)
{
    service.markAttendance(
        1, 1, AttendanceStatus::Absent
    );

    service.markAttendance(
        1, 1, AttendanceStatus::Late
    );

    auto records = repository.getAttendance();

    ASSERT_EQ(records.size(), 1);

    EXPECT_EQ(records[0].getStatus(), AttendanceStatus::Late);
}

TEST_F(AttendanceServiceTest, GetStudentsByGroup)
{
    auto students = service.getStudentsByGroup(1);

    ASSERT_EQ(students.size(), 2);

    EXPECT_EQ(students[0].getName(), "Ivan");
    EXPECT_EQ(students[1].getName(), "Anna");
}

TEST_F(AttendanceServiceTest, GetLessonAttendance)
{
    service.markAttendance(
        1, 1, AttendanceStatus::Present
    );

    auto records = service.getLessonAttendance(1);

    ASSERT_EQ(records.size(), 2);

    EXPECT_EQ(records[0].getStudentId(), 1);
    EXPECT_EQ(records[0].getStatus(), AttendanceStatus::Present);

    EXPECT_EQ(records[1].getStudentId(), 2);
    EXPECT_EQ(records[1].getStatus(), AttendanceStatus::NotMarked);

    EXPECT_EQ(repository.getAttendance().size(), 1);
}

TEST_F(AttendanceServiceTest, GetStudentAttendance)
{
    service.markAttendance(
        1, 1, AttendanceStatus::Present
    );

    service.markAttendance(
        2, 1, AttendanceStatus::Absent
    );

    auto records = service.getStudentAttendance(1);

    ASSERT_EQ(records.size(), 1);

    EXPECT_EQ(records[0].getStudentId(), 1);
    EXPECT_EQ(records[0].getStatus(), AttendanceStatus::Present);
}

TEST_F(AttendanceServiceTest, InvalidStatus)
{
    EXPECT_THROW(
        service.markAttendance(
            1, 1, static_cast<AttendanceStatus>(100)
        ),
        std::invalid_argument
    );

    EXPECT_TRUE(repository.getAttendance().empty());
}