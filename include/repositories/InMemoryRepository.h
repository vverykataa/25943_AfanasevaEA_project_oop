#ifndef IN_MEMORY_REPOSITORY_H
#define IN_MEMORY_REPOSITORY_H
#include "repositories/IRepository.h"

/**
 * @brief Stores data in memory.
 *
 * Uses vectors to store objects.
 * Data is not saved after the program closes.
 * This class is also used in tests.
 */
class InMemoryRepository : public IRepository
{
private:
    std::vector<Student> students;            ///< List of students.
    std::vector<Teacher> teachers;            ///< List of teachers.
    std::vector<Group> groups;                ///< List of groups.
    std::vector<Subject> subjects;            ///< List of subjects.
    std::vector<Lesson> lessons;              ///< List of lessons.
    std::vector<AttendanceRecord> attendance; ///< Attendance records.

public:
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
     * @brief Repository destructor.
     */
    ~InMemoryRepository() override = default;
};

#endif