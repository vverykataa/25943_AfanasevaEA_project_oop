#include <gtest/gtest.h>
#include <stdexcept>
#include <QTemporaryDir>
#include "repositories/SQLiteRepository.h"
#include "services/AttendanceService.h"

class SQLiteRepositoryTest : public ::testing::Test
{
protected:
    SQLiteRepository repository{":memory:"};
    AttendanceService service{repository};

    void SetUp() override
    {
        service.addGroup(Group(1, "25943"));
        service.addGroup(Group(2, "25944"));

        service.addStudent(Student(1, "Ivan", 1));
        service.addStudent(Student(2, "Anna", 1));

        service.addTeacher(
            Teacher(1, "Petr", "Math")
        );

        service.addSubject(Subject(1, "OOP"));

        service.addLesson(
            Lesson(1, "2026-12-01", "09:00", 1, 1, 1)
        );
    }
};

TEST(SQLiteTest, EmptyRepository)
{
    SQLiteRepository repository(":memory:");

    EXPECT_TRUE(repository.getStudents().empty());
    EXPECT_TRUE(repository.getTeachers().empty());
    EXPECT_TRUE(repository.getGroups().empty());
    EXPECT_TRUE(repository.getSubjects().empty());
    EXPECT_TRUE(repository.getLessons().empty());
    EXPECT_TRUE(repository.getAttendance().empty());
}

TEST_F(SQLiteRepositoryTest, AddData)
{
    auto groups = repository.getGroups();
    auto students = repository.getStudents();
    auto teachers = repository.getTeachers();
    auto subjects = repository.getSubjects();
    auto lessons = repository.getLessons();

    ASSERT_EQ(groups.size(), 2);
    ASSERT_EQ(students.size(), 2);
    ASSERT_EQ(teachers.size(), 1);
    ASSERT_EQ(subjects.size(), 1);
    ASSERT_EQ(lessons.size(), 1);

    EXPECT_EQ(groups[0].getName(), "25943");

    EXPECT_EQ(students[0].getId(), 1);
    EXPECT_EQ(students[0].getName(), "Ivan");
    EXPECT_EQ(students[0].getGroupId(), 1);

    EXPECT_EQ(teachers[0].getName(), "Petr");
    EXPECT_EQ(teachers[0].getDepartment(), "Math");

    EXPECT_EQ(subjects[0].getName(), "OOP");

    EXPECT_EQ(lessons[0].getDate(), "2026-12-01");
    EXPECT_EQ(lessons[0].getTime(), "09:00");
    EXPECT_EQ(lessons[0].getGroupId(), 1);
    EXPECT_EQ(lessons[0].getSubjectId(), 1);
    EXPECT_EQ(lessons[0].getTeacherId(), 1);
}

TEST_F(SQLiteRepositoryTest, DuplicateIds)
{
    EXPECT_THROW(
        repository.addGroup(Group(1, "25945")),
        std::invalid_argument
    );

    EXPECT_THROW(
        repository.addStudent(Student(1, "Alex", 1)),
        std::invalid_argument
    );

    EXPECT_THROW(
        repository.addTeacher(Teacher(1, "John", "Math")),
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

    EXPECT_EQ(repository.getGroups().size(), 2);
    EXPECT_EQ(repository.getStudents().size(), 2);
    EXPECT_EQ(repository.getTeachers().size(), 1);
    EXPECT_EQ(repository.getSubjects().size(), 1);
    EXPECT_EQ(repository.getLessons().size(), 1);
}

TEST_F(SQLiteRepositoryTest, UpdateData)
{
    service.updateStudent(
        Student(1, "Alex", 2)
    );

    service.updateTeacher(
        Teacher(1, "John", "Physics")
    );

    auto students = repository.getStudents();
    auto teachers = repository.getTeachers();

    ASSERT_EQ(students.size(), 2);
    ASSERT_EQ(teachers.size(), 1);

    EXPECT_EQ(students[0].getName(), "Alex");
    EXPECT_EQ(students[0].getGroupId(), 2);

    EXPECT_EQ(teachers[0].getName(), "John");
    EXPECT_EQ(teachers[0].getDepartment(), "Physics");
}

TEST_F(SQLiteRepositoryTest, RemoveData)
{
    service.addTeacher(
        Teacher(2, "John", "Math")
    );

    service.removeStudent(2);
    service.removeTeacher(2);

    auto students = repository.getStudents();
    auto teachers = repository.getTeachers();

    ASSERT_EQ(students.size(), 1);
    ASSERT_EQ(teachers.size(), 1);

    EXPECT_EQ(students[0].getId(), 1);
    EXPECT_EQ(teachers[0].getId(), 1);
}

TEST_F(SQLiteRepositoryTest, MissingData)
{
    EXPECT_THROW(
        repository.updateStudent(
            Student(100, "Alex", 1)
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        repository.updateTeacher(
            Teacher(100, "John", "Math")
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        repository.removeStudent(100),
        std::invalid_argument
    );

    EXPECT_THROW(
        repository.removeTeacher(100),
        std::invalid_argument
    );
}

TEST_F(SQLiteRepositoryTest, ChangeAttendance)
{
    service.markAttendance(
        1, 1, AttendanceStatus::Absent
    );

    auto records = repository.getAttendance();

    ASSERT_EQ(records.size(), 1);

    EXPECT_EQ(
        records[0].getStatus(),
        AttendanceStatus::Absent
    );

    service.markAttendance(
        1, 1, AttendanceStatus::Late
    );

    records = repository.getAttendance();

    ASSERT_EQ(records.size(), 1);

    EXPECT_EQ(records[0].getStudentId(), 1);
    EXPECT_EQ(records[0].getLessonId(), 1);

    EXPECT_EQ(
        records[0].getStatus(),
        AttendanceStatus::Late
    );
}

TEST_F(SQLiteRepositoryTest, ForeignKeys)
{
    EXPECT_THROW(
        repository.addStudent(
            Student(3, "Alex", 100)
        ),
        std::runtime_error
    );

    EXPECT_THROW(
        repository.addLesson(
            Lesson(2, "2026-12-01", "10:00", 1, 1, 100)
        ),
        std::runtime_error
    );

    EXPECT_THROW(
        repository.saveAttendance(
            AttendanceRecord(
                100, 1, AttendanceStatus::Present
            )
        ),
        std::runtime_error
    );

    EXPECT_THROW(
        repository.removeTeacher(1),
        std::runtime_error
    );

    service.markAttendance(
        1, 1, AttendanceStatus::Present
    );

    EXPECT_THROW(
        repository.removeStudent(1),
        std::runtime_error
    );
}

TEST(SQLiteTest, SeparateConnections)
{
    SQLiteRepository first(":memory:");
    SQLiteRepository second(":memory:");

    first.addGroup(Group(1, "25943"));

    EXPECT_EQ(first.getGroups().size(), 1);
    EXPECT_TRUE(second.getGroups().empty());
}

TEST(SQLiteTest, SaveFile)
{
    QTemporaryDir directory;

    ASSERT_TRUE(directory.isValid());

    std::string fileName =
        directory.filePath("test.db").toStdString();

    {
        SQLiteRepository repository(fileName);
        AttendanceService service(repository);

        service.addGroup(Group(1, "25943"));
        service.addStudent(Student(1, "Ivan", 1));

        service.addTeacher(
            Teacher(1, "Petr", "Math")
        );

        service.addSubject(Subject(1, "OOP"));

        service.addLesson(
            Lesson(1, "2026-12-01", "09:00", 1, 1, 1)
        );

        service.markAttendance(
            1, 1, AttendanceStatus::Present
        );
    }

    {
        SQLiteRepository repository(fileName);

        auto students = repository.getStudents();
        auto records = repository.getAttendance();

        ASSERT_EQ(students.size(), 1);
        ASSERT_EQ(records.size(), 1);

        EXPECT_EQ(repository.getGroups().size(), 1);
        EXPECT_EQ(repository.getTeachers().size(), 1);
        EXPECT_EQ(repository.getSubjects().size(), 1);
        EXPECT_EQ(repository.getLessons().size(), 1);

        EXPECT_EQ(students[0].getName(), "Ivan");

        EXPECT_EQ(
            records[0].getStatus(),
            AttendanceStatus::Present
        );
    }
}

TEST(SQLiteTest, InvalidFile)
{
    QTemporaryDir directory;

    ASSERT_TRUE(directory.isValid());

    std::string fileName =
        directory.filePath("missing/test.db").toStdString();

    EXPECT_THROW(
        SQLiteRepository{fileName},
        std::runtime_error
    );
}