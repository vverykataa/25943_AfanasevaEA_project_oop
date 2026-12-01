#ifndef ATTENDANCE_RECORD_H
#define ATTENDANCE_RECORD_H
#include "models/AttendanceStatus.h"

class AttendanceRecord
{
private:
    int studentId;
    int lessonId;
    AttendanceStatus status;

public:
    AttendanceRecord(
        int studentId,
        int lessonId,
        AttendanceStatus status = AttendanceStatus::NotMarked);

    int getStudentId() const;
    int getLessonId() const;

    AttendanceStatus getStatus() const;

    void setStatus(AttendanceStatus status);
};

#endif