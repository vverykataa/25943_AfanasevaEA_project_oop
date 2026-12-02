#include "repositories/SQLiteRepository.h"
#include <QSqlError>
#include <QUuid>
#include <stdexcept>

SQLiteRepository::SQLiteRepository(
    const std::string &fileName)
    : connectionName(
        QUuid::createUuid().toString(QUuid::WithoutBraces))
{
    db = QSqlDatabase::addDatabase(
        "QSQLITE", connectionName
    );

    try
    {
        db.setDatabaseName(
            QString::fromStdString(fileName)
        );

        if (!db.open())
        {
            throw std::runtime_error(
                db.lastError().text().toStdString()
            );
        }

        runQuery("PRAGMA foreign_keys = ON");

        createTables();
    }
    catch (...)
    {
        closeDatabase();
        throw;
    }
}

SQLiteRepository::~SQLiteRepository()
{
    closeDatabase();
}

void SQLiteRepository::closeDatabase()
{
    db.close();
    db = QSqlDatabase();

    QSqlDatabase::removeDatabase(connectionName);
}

QSqlQuery SQLiteRepository::runQuery(
    const QString &sql,
    std::initializer_list<QVariant> values) const
{
    QSqlQuery query(db);

    if (!query.prepare(sql))
    {
        throw std::runtime_error(
            query.lastError().text().toStdString()
        );
    }

    for (const QVariant &value : values)
    {
        query.addBindValue(value);
    }

    if (!query.exec())
    {
        throw std::runtime_error(
            query.lastError().text().toStdString()
        );
    }

    return query;
}

void SQLiteRepository::checkInsert(
    const QSqlQuery &query) const
{
    if (query.numRowsAffected() == 0)
    {
        throw std::invalid_argument("ID already exists");
    }
}

void SQLiteRepository::checkChange(
    const QSqlQuery &query) const
{
    if (query.numRowsAffected() == 0)
    {
        throw std::invalid_argument("Item not found");
    }
}

void SQLiteRepository::createTables()
{
    runQuery(R"(
        CREATE TABLE IF NOT EXISTS student_groups (
            id INTEGER PRIMARY KEY,
            name TEXT NOT NULL
        )
    )");

    runQuery(R"(
        CREATE TABLE IF NOT EXISTS teachers (
            id INTEGER PRIMARY KEY,
            name TEXT NOT NULL,
            department TEXT NOT NULL
        )
    )");

    runQuery(R"(
        CREATE TABLE IF NOT EXISTS subjects (
            id INTEGER PRIMARY KEY,
            name TEXT NOT NULL
        )
    )");

    runQuery(R"(
        CREATE TABLE IF NOT EXISTS students (
            id INTEGER PRIMARY KEY,
            name TEXT NOT NULL,
            group_id INTEGER NOT NULL,

            FOREIGN KEY (group_id)
                REFERENCES student_groups(id)
                ON DELETE RESTRICT
        )
    )");

    runQuery(R"(
        CREATE TABLE IF NOT EXISTS lessons (
            id INTEGER PRIMARY KEY,
            date TEXT NOT NULL,
            time TEXT NOT NULL,

            group_id INTEGER NOT NULL,
            subject_id INTEGER NOT NULL,
            teacher_id INTEGER NOT NULL,

            FOREIGN KEY (group_id)
                REFERENCES student_groups(id)
                ON DELETE RESTRICT,

            FOREIGN KEY (subject_id)
                REFERENCES subjects(id)
                ON DELETE RESTRICT,

            FOREIGN KEY (teacher_id)
                REFERENCES teachers(id)
                ON DELETE RESTRICT
        )
    )");

    runQuery(R"(
        CREATE TABLE IF NOT EXISTS attendance (
            student_id INTEGER NOT NULL,
            lesson_id INTEGER NOT NULL,
            status INTEGER NOT NULL
                CHECK (status BETWEEN 0 AND 4),

            PRIMARY KEY (student_id, lesson_id),

            FOREIGN KEY (student_id)
                REFERENCES students(id)
                ON DELETE RESTRICT,

            FOREIGN KEY (lesson_id)
                REFERENCES lessons(id)
                ON DELETE RESTRICT
        )
    )");
}

void SQLiteRepository::addStudent(
    const Student &student)
{
    checkInsert(runQuery(
        "INSERT INTO students (id, name, group_id) "
        "VALUES (?, ?, ?) "
        "ON CONFLICT(id) DO NOTHING",
        {
            student.getId(),
            QString::fromStdString(student.getName()),
            student.getGroupId()
        }
    ));
}

void SQLiteRepository::addTeacher(
    const Teacher &teacher)
{
    checkInsert(runQuery(
        "INSERT INTO teachers (id, name, department) "
        "VALUES (?, ?, ?) "
        "ON CONFLICT(id) DO NOTHING",
        {
            teacher.getId(),
            QString::fromStdString(teacher.getName()),
            QString::fromStdString(teacher.getDepartment())
        }
    ));
}

void SQLiteRepository::addGroup(
    const Group &group)
{
    checkInsert(runQuery(
        "INSERT INTO student_groups (id, name) "
        "VALUES (?, ?) "
        "ON CONFLICT(id) DO NOTHING",
        {
            group.getId(),
            QString::fromStdString(group.getName())
        }
    ));
}

void SQLiteRepository::addSubject(
    const Subject &subject)
{
    checkInsert(runQuery(
        "INSERT INTO subjects (id, name) "
        "VALUES (?, ?) "
        "ON CONFLICT(id) DO NOTHING",
        {
            subject.getId(),
            QString::fromStdString(subject.getName())
        }
    ));
}

void SQLiteRepository::addLesson(
    const Lesson &lesson)
{
    checkInsert(runQuery(
        "INSERT INTO lessons "
        "(id, date, time, group_id, subject_id, teacher_id) "
        "VALUES (?, ?, ?, ?, ?, ?) "
        "ON CONFLICT(id) DO NOTHING",
        {
            lesson.getId(),
            QString::fromStdString(lesson.getDate()),
            QString::fromStdString(lesson.getTime()),
            lesson.getGroupId(),
            lesson.getSubjectId(),
            lesson.getTeacherId()
        }
    ));
}

void SQLiteRepository::updateStudent(
    const Student &student)
{
    checkChange(runQuery(
        "UPDATE students "
        "SET name = ?, group_id = ? "
        "WHERE id = ?",
        {
            QString::fromStdString(student.getName()),
            student.getGroupId(),
            student.getId()
        }
    ));
}

void SQLiteRepository::updateTeacher(
    const Teacher &teacher)
{
    checkChange(runQuery(
        "UPDATE teachers "
        "SET name = ?, department = ? "
        "WHERE id = ?",
        {
            QString::fromStdString(teacher.getName()),
            QString::fromStdString(teacher.getDepartment()),
            teacher.getId()
        }
    ));
}

void SQLiteRepository::removeStudent(int id)
{
    checkChange(runQuery(
        "DELETE FROM students WHERE id = ?",
        {id}
    ));
}

void SQLiteRepository::removeTeacher(int id)
{
    checkChange(runQuery(
        "DELETE FROM teachers WHERE id = ?",
        {id}
    ));
}

void SQLiteRepository::saveAttendance(
    const AttendanceRecord &record)
{
    runQuery(
        "INSERT INTO attendance "
        "(student_id, lesson_id, status) "
        "VALUES (?, ?, ?) "
        "ON CONFLICT(student_id, lesson_id) "
        "DO UPDATE SET status = excluded.status",
        {
            record.getStudentId(),
            record.getLessonId(),
            static_cast<int>(record.getStatus())
        }
    );
}

std::vector<Student>
SQLiteRepository::getStudents() const
{
    auto query = runQuery(
        "SELECT id, name, group_id "
        "FROM students ORDER BY id"
    );

    std::vector<Student> result;

    while (query.next())
    {
        result.emplace_back(
            query.value(0).toInt(),
            query.value(1).toString().toStdString(),
            query.value(2).toInt()
        );
    }

    return result;
}

std::vector<Teacher>
SQLiteRepository::getTeachers() const
{
    auto query = runQuery(
        "SELECT id, name, department "
        "FROM teachers ORDER BY id"
    );

    std::vector<Teacher> result;

    while (query.next())
    {
        result.emplace_back(
            query.value(0).toInt(),
            query.value(1).toString().toStdString(),
            query.value(2).toString().toStdString()
        );
    }

    return result;
}

std::vector<Group>
SQLiteRepository::getGroups() const
{
    auto query = runQuery(
        "SELECT id, name "
        "FROM student_groups ORDER BY id"
    );

    std::vector<Group> result;

    while (query.next())
    {
        result.emplace_back(
            query.value(0).toInt(),
            query.value(1).toString().toStdString()
        );
    }

    return result;
}

std::vector<Subject>
SQLiteRepository::getSubjects() const
{
    auto query = runQuery(
        "SELECT id, name "
        "FROM subjects ORDER BY id"
    );

    std::vector<Subject> result;

    while (query.next())
    {
        result.emplace_back(
            query.value(0).toInt(),
            query.value(1).toString().toStdString()
        );
    }

    return result;
}

std::vector<Lesson>
SQLiteRepository::getLessons() const
{
    auto query = runQuery(
        "SELECT id, date, time, "
        "group_id, subject_id, teacher_id "
        "FROM lessons ORDER BY id"
    );

    std::vector<Lesson> result;

    while (query.next())
    {
        result.emplace_back(
            query.value(0).toInt(),
            query.value(1).toString().toStdString(),
            query.value(2).toString().toStdString(),
            query.value(3).toInt(),
            query.value(4).toInt(),
            query.value(5).toInt()
        );
    }

    return result;
}

std::vector<AttendanceRecord>
SQLiteRepository::getAttendance() const
{
    auto query = runQuery(
        "SELECT student_id, lesson_id, status "
        "FROM attendance "
        "ORDER BY student_id, lesson_id"
    );

    std::vector<AttendanceRecord> result;

    while (query.next())
    {
        result.emplace_back(
            query.value(0).toInt(),
            query.value(1).toInt(),
            static_cast<AttendanceStatus>(
                query.value(2).toInt()
            )
        );
    }

    return result;
}