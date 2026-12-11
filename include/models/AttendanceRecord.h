#ifndef ATTENDANCE_RECORD_H
#define ATTENDANCE_RECORD_H
#include "models/AttendanceStatus.h"

/**
 * @brief Stores student attendance for one lesson.
 */
class AttendanceRecord
{
private:
    int studentId;           ///< Student ID.
    int lessonId;            ///< Lesson ID.
    AttendanceStatus status; ///< Attendance status.

public:
    /**
     * @brief Creates an attendance record.
     * @param studentId Student ID.
     * @param lessonId Lesson ID.
     * @param status Attendance status.
     * @throws std::invalid_argument If the data is invalid.
     */
    AttendanceRecord(
        int studentId,
        int lessonId,
        AttendanceStatus status = AttendanceStatus::NotMarked);

    /**
     * @brief Returns the student ID.
     * @return Student ID.
     */
    int getStudentId() const;

    /**
     * @brief Returns the lesson ID.
     * @return Lesson ID.
     */
    int getLessonId() const;

    /**
     * @brief Returns the attendance status.
     * @return Attendance status.
     */
    AttendanceStatus getStatus() const;

    /**
     * @brief Changes the attendance status.
     * @param status New attendance status.
     * @throws std::invalid_argument If the status is invalid.
     */
    void setStatus(AttendanceStatus status);
};

#endif