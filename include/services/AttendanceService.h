#ifndef ATTENDANCE_SERVICE_H
#define ATTENDANCE_SERVICE_H
#include "repositories/IRepository.h"

/**
 * @brief Manages attendance and checks data.
 *
 * Uses a repository to read and save data.
 * Checks data before saving it.
 */
class AttendanceService
{
private:
    IRepository &repository; ///< Repository for data storage.

public:
    /**
     * @brief Creates an attendance service.
     * @param repository Repository for working with data.
     */
    explicit AttendanceService(IRepository &repository);

    /**
     * @brief Adds a student.
     * @param student Student to add.
     * @throws std::invalid_argument If the group is not found.
     */
    void addStudent(const Student &student);

    /**
     * @brief Adds a teacher.
     * @param teacher Teacher to add.
     */
    void addTeacher(const Teacher &teacher);

    /**
     * @brief Adds a group.
     * @param group Group to add.
     */
    void addGroup(const Group &group);

    /**
     * @brief Adds a subject.
     * @param subject Subject to add.
     */
    void addSubject(const Subject &subject);

    /**
     * @brief Adds a lesson.
     * @param lesson Lesson to add.
     * @throws std::invalid_argument If the group, subject
     * or teacher is not found.
     */
    void addLesson(const Lesson &lesson);

    /**
     * @brief Updates student data.
     *
     * A student with attendance records cannot change groups.
     *
     * @param student Student with new data.
     * @throws std::invalid_argument If the update is not valid.
     */
    void updateStudent(const Student &student);

    /**
     * @brief Updates teacher data.
     * @param teacher Teacher with new data.
     */
    void updateTeacher(const Teacher &teacher);

    /**
     * @brief Removes a student.
     * @param id Student ID.
     * @throws std::invalid_argument If the student has
     * attendance records or is not found.
     */
    void removeStudent(int id);

    /**
     * @brief Removes a teacher.
     * @param id Teacher ID.
     * @throws std::invalid_argument If the teacher has
     * lessons or is not found.
     */
    void removeTeacher(int id);

    /**
     * @brief Saves student attendance for a lesson.
     *
     * The student and the lesson must have the same group.
     *
     * @param studentId Student ID.
     * @param lessonId Lesson ID.
     * @param status Attendance status.
     * @throws std::invalid_argument If the data is invalid.
     */
    void markAttendance(
        int studentId,
        int lessonId,
        AttendanceStatus status
    );

    /**
     * @brief Returns students from a group.
     * @param groupId Group ID.
     * @return List of students in the group.
     * @throws std::invalid_argument If the group is not found.
     */
    std::vector<Student> getStudentsByGroup(int groupId) const;

    /**
     * @brief Returns attendance for a lesson.
     *
     * If a student has no record, the status is NotMarked.
     *
     * @param lessonId Lesson ID.
     * @return List of attendance records.
     * @throws std::invalid_argument If the lesson is not found.
     */
    std::vector<AttendanceRecord>
    getLessonAttendance(int lessonId) const;

    /**
     * @brief Returns saved attendance records for a student.
     * @param studentId Student ID.
     * @return List of student attendance records.
     * @throws std::invalid_argument If the student is not found.
     */
    std::vector<AttendanceRecord>
    getStudentAttendance(int studentId) const;
};

#endif