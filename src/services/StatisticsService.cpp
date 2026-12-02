#include "services/StatisticsService.h"
#include <stdexcept>
#include <vector>

namespace
{
    template <typename T>
    T findItem(const std::vector<T> &items,
               int id,
               const char *message)
    {
        for (const T &item : items)
        {
            if (item.getId() == id)
            {
                return item;
            }
        }

        throw std::invalid_argument(message);
    }
}

StatisticsService::StatisticsService(
    IRepository &repository)
    : repository(repository),
      attendanceService(repository)
{
}

void StatisticsService::countLesson(
    AttendanceStats &stats,
    int lessonId,
    int studentId) const
{
    auto records =
        attendanceService.getLessonAttendance(lessonId);

    for (const AttendanceRecord &record : records)
    {
        if (studentId == 0 ||
            record.getStudentId() == studentId)
        {
            stats.add(record.getStatus());
        }
    }
}

AttendanceStats StatisticsService::getStudentStats(
    int studentId) const
{
    Student student = findItem(
        repository.getStudents(),
        studentId,
        "Student not found"
    );

    AttendanceStats stats;

    for (const Lesson &lesson : repository.getLessons())
    {
        if (lesson.getGroupId() == student.getGroupId())
        {
            countLesson(stats, lesson.getId(), studentId);
        }
    }

    return stats;
}

AttendanceStats StatisticsService::getGroupStats(
    int groupId) const
{
    findItem(
        repository.getGroups(),
        groupId,
        "Group not found"
    );

    AttendanceStats stats;

    for (const Lesson &lesson : repository.getLessons())
    {
        if (lesson.getGroupId() == groupId)
        {
            countLesson(stats, lesson.getId());
        }
    }

    return stats;
}

AttendanceStats StatisticsService::getSubjectStats(
    int subjectId) const
{
    findItem(
        repository.getSubjects(),
        subjectId,
        "Subject not found"
    );

    AttendanceStats stats;

    for (const Lesson &lesson : repository.getLessons())
    {
        if (lesson.getSubjectId() == subjectId)
        {
            countLesson(stats, lesson.getId());
        }
    }

    return stats;
}

AttendanceStats StatisticsService::getLessonStats(
    int lessonId) const
{
    AttendanceStats stats;

    countLesson(stats, lessonId);

    return stats;
}