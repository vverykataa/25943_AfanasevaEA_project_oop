#ifndef STATISTICS_SERVICE_H
#define STATISTICS_SERVICE_H
#include "models/AttendanceStats.h"
#include "services/AttendanceService.h"
#include "repositories/IRepository.h"

class StatisticsService
{
private:
    IRepository &repository;
    AttendanceService attendanceService;

    void countLesson(
        AttendanceStats &stats,
        int lessonId,
        int studentId = 0
    ) const;

public:
    explicit StatisticsService(IRepository &repository);

    AttendanceStats getStudentStats(int studentId) const;
    AttendanceStats getGroupStats(int groupId) const;
    AttendanceStats getSubjectStats(int subjectId) const;
    AttendanceStats getLessonStats(int lessonId) const;
};

#endif