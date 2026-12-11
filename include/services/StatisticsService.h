#ifndef STATISTICS_SERVICE_H
#define STATISTICS_SERVICE_H
#include "models/AttendanceStats.h"
#include "services/AttendanceService.h"
#include "repositories/IRepository.h"

/**
 * @brief Calculates attendance statistics.
 *
 * Calculates statistics for students, groups,
 * subjects and lessons.
 */
class StatisticsService
{
private:
    IRepository &repository;             ///< Data repository.
    AttendanceService attendanceService; ///< Attendance service.

    /**
     * @brief Adds lesson attendance to the statistics.
     * @param stats Statistics to update.
     * @param lessonId Lesson ID.
     * @param studentId Student ID. Zero means all students.
     */
    void countLesson(
        AttendanceStats &stats,
        int lessonId,
        int studentId = 0
    ) const;

public:
    /**
     * @brief Creates a statistics service.
     * @param repository Repository for reading data.
     */
    explicit StatisticsService(IRepository &repository);

    /**
     * @brief Calculates statistics for a student.
     * @param studentId Student ID.
     * @return Student attendance statistics.
     * @throws std::invalid_argument If the student is not found.
     */
    AttendanceStats getStudentStats(int studentId) const;

    /**
     * @brief Calculates statistics for a group.
     * @param groupId Group ID.
     * @return Group attendance statistics.
     * @throws std::invalid_argument If the group is not found.
     */
    AttendanceStats getGroupStats(int groupId) const;

    /**
     * @brief Calculates statistics for a subject.
     * @param subjectId Subject ID.
     * @return Subject attendance statistics.
     * @throws std::invalid_argument If the subject is not found.
     */
    AttendanceStats getSubjectStats(int subjectId) const;

    /**
     * @brief Calculates statistics for a lesson.
     * @param lessonId Lesson ID.
     * @return Lesson attendance statistics.
     * @throws std::invalid_argument If the lesson is not found.
     */
    AttendanceStats getLessonStats(int lessonId) const;
};

#endif