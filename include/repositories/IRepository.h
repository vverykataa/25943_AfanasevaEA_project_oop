#ifndef IREPOSITORY_H
#define IREPOSITORY_H
#include <vector>
#include "models/Student.h"
#include "models/Teacher.h"
#include "models/Group.h"
#include "models/Subject.h"
#include "models/Lesson.h"
#include "models/AttendanceRecord.h"

/**
 * @brief Common interface for data storage.
 *
 * Defines methods for adding, changing, removing
 * and reading data.
 */
class IRepository
{
public:
    /**
     * @brief Adds a student.
     * @param student Student to add.
     */
    virtual void addStudent(const Student &student) = 0;

    /**
     * @brief Adds a teacher.
     * @param teacher Teacher to add.
     */
    virtual void addTeacher(const Teacher &teacher) = 0;

    /**
     * @brief Adds a group.
     * @param group Group to add.
     */
    virtual void addGroup(const Group &group) = 0;

    /**
     * @brief Adds a subject.
     * @param subject Subject to add.
     */
    virtual void addSubject(const Subject &subject) = 0;

    /**
     * @brief Adds a lesson.
     * @param lesson Lesson to add.
     */
    virtual void addLesson(const Lesson &lesson) = 0;

    /**
     * @brief Updates student data.
     * @param student Student with new data.
     */
    virtual void updateStudent(const Student &student) = 0;

    /**
     * @brief Updates teacher data.
     * @param teacher Teacher with new data.
     */
    virtual void updateTeacher(const Teacher &teacher) = 0;

    /**
     * @brief Removes a student.
     * @param id Student ID.
     */
    virtual void removeStudent(int id) = 0;

    /**
     * @brief Removes a teacher.
     * @param id Teacher ID.
     */
    virtual void removeTeacher(int id) = 0;

    /**
     * @brief Saves or updates an attendance record.
     * @param record Attendance record.
     */
    virtual void saveAttendance(
        const AttendanceRecord &record) = 0;

    /**
     * @brief Returns all students.
     * @return List of students.
     */
    virtual std::vector<Student> getStudents() const = 0;

    /**
     * @brief Returns all teachers.
     * @return List of teachers.
     */
    virtual std::vector<Teacher> getTeachers() const = 0;

    /**
     * @brief Returns all groups.
     * @return List of groups.
     */
    virtual std::vector<Group> getGroups() const = 0;

    /**
     * @brief Returns all subjects.
     * @return List of subjects.
     */
    virtual std::vector<Subject> getSubjects() const = 0;

    /**
     * @brief Returns all lessons.
     * @return List of lessons.
     */
    virtual std::vector<Lesson> getLessons() const = 0;

    /**
     * @brief Returns all attendance records.
     * @return List of attendance records.
     */
    virtual std::vector<AttendanceRecord>
    getAttendance() const = 0;

    /**
     * @brief Virtual destructor.
     */
    virtual ~IRepository() = default;
};

#endif