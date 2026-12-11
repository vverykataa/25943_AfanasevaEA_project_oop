#ifndef SQLITE_REPOSITORY_H
#define SQLITE_REPOSITORY_H
#include "repositories/IRepository.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QVariant>
#include <initializer_list>

/**
 * @brief Stores data in a SQLite database.
 *
 * Uses Qt SQL to work with the database.
 * Data can be loaded again after the program closes.
 */
class SQLiteRepository : public IRepository
{
private:
    QSqlDatabase db;        ///< Database connection.
    QString connectionName; ///< Connection name.

    /**
     * @brief Creates database tables if they do not exist.
     */
    void createTables();

    /**
     * @brief Closes and removes the database connection.
     */
    void closeDatabase();

    /**
     * @brief Runs an SQL query.
     * @param sql SQL command.
     * @param values Values for the SQL command.
     * @return Executed SQL query.
     * @throws std::runtime_error If the query fails.
     */
    QSqlQuery runQuery(
        const QString &sql,
        std::initializer_list<QVariant> values = {}
    ) const;

    /**
     * @brief Checks if a new item was added.
     * @param query Executed SQL query.
     * @throws std::invalid_argument If the ID already exists.
     */
    void checkInsert(const QSqlQuery &query) const;

    /**
     * @brief Checks if an item was changed or removed.
     * @param query Executed SQL query.
     * @throws std::invalid_argument If the item was not found.
     */
    void checkChange(const QSqlQuery &query) const;

public:
    /**
     * @brief Opens a SQLite database.
     * @param fileName Database file name.
     * @throws std::runtime_error If a database error occurs.
     */
    explicit SQLiteRepository(const std::string &fileName);

    /**
     * @brief Copy constructor is disabled.
     */
    SQLiteRepository(const SQLiteRepository &) = delete;

    /**
     * @brief Copy assignment is disabled.
     */
    SQLiteRepository &operator=(const SQLiteRepository &) = delete;

    /// @copydoc IRepository::addStudent
    void addStudent(const Student &student) override;

    /// @copydoc IRepository::addTeacher
    void addTeacher(const Teacher &teacher) override;

    /// @copydoc IRepository::addGroup
    void addGroup(const Group &group) override;

    /// @copydoc IRepository::addSubject
    void addSubject(const Subject &subject) override;

    /// @copydoc IRepository::addLesson
    void addLesson(const Lesson &lesson) override;

    /// @copydoc IRepository::updateStudent
    void updateStudent(const Student &student) override;

    /// @copydoc IRepository::updateTeacher
    void updateTeacher(const Teacher &teacher) override;

    /// @copydoc IRepository::removeStudent
    void removeStudent(int id) override;

    /// @copydoc IRepository::removeTeacher
    void removeTeacher(int id) override;

    /// @copydoc IRepository::saveAttendance
    void saveAttendance(
        const AttendanceRecord &record) override;

    /// @copydoc IRepository::getStudents
    std::vector<Student> getStudents() const override;

    /// @copydoc IRepository::getTeachers
    std::vector<Teacher> getTeachers() const override;

    /// @copydoc IRepository::getGroups
    std::vector<Group> getGroups() const override;

    /// @copydoc IRepository::getSubjects
    std::vector<Subject> getSubjects() const override;

    /// @copydoc IRepository::getLessons
    std::vector<Lesson> getLessons() const override;

    /// @copydoc IRepository::getAttendance
    std::vector<AttendanceRecord>
    getAttendance() const override;

    /**
     * @brief Closes the database when the object is destroyed.
     */
    ~SQLiteRepository() override;
};

#endif