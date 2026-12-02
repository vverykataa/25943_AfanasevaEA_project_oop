#ifndef SQLITE_REPOSITORY_H
#define SQLITE_REPOSITORY_H
#include "repositories/IRepository.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QVariant>
#include <initializer_list>

class SQLiteRepository : public IRepository
{
private:
    QSqlDatabase db;
    QString connectionName;

    void createTables();
    void closeDatabase();

    QSqlQuery runQuery(
        const QString &sql,
        std::initializer_list<QVariant> values = {}
    ) const;

    void checkInsert(const QSqlQuery &query) const;
    void checkChange(const QSqlQuery &query) const;

public:
    explicit SQLiteRepository(const std::string &fileName);

    SQLiteRepository(const SQLiteRepository &) = delete;
    SQLiteRepository &operator=(const SQLiteRepository &) = delete;

    void addStudent(const Student &student) override;
    void addTeacher(const Teacher &teacher) override;
    void addGroup(const Group &group) override;
    void addSubject(const Subject &subject) override;
    void addLesson(const Lesson &lesson) override;

    void updateStudent(const Student &student) override;
    void updateTeacher(const Teacher &teacher) override;

    void removeStudent(int id) override;
    void removeTeacher(int id) override;

    void saveAttendance(
        const AttendanceRecord &record) override;

    std::vector<Student> getStudents() const override;
    std::vector<Teacher> getTeachers() const override;
    std::vector<Group> getGroups() const override;
    std::vector<Subject> getSubjects() const override;
    std::vector<Lesson> getLessons() const override;

    std::vector<AttendanceRecord>
    getAttendance() const override;

    ~SQLiteRepository() override;
};

#endif