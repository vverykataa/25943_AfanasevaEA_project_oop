#include "models/AttendanceRecord.h"
#include <stdexcept>

AttendanceRecord::AttendanceRecord(
    int studentId,
    int lessonId,
    AttendanceStatus status)
    : studentId(studentId),
      lessonId(lessonId)
{
    if (studentId <= 0 || lessonId <= 0)
    {
        throw std::invalid_argument("Invalid ID");
    }

    setStatus(status);
}

int AttendanceRecord::getStudentId() const
{
    return studentId;
}

int AttendanceRecord::getLessonId() const
{
    return lessonId;
}

AttendanceStatus AttendanceRecord::getStatus() const
{
    return status;
}

void AttendanceRecord::setStatus(AttendanceStatus status)
{
    switch (status)
    {
    case AttendanceStatus::Present:
    case AttendanceStatus::Absent:
    case AttendanceStatus::Late:
    case AttendanceStatus::Excused:
    case AttendanceStatus::NotMarked:
        this->status = status;
        break;

    default:
        throw std::invalid_argument("Invalid status");
    }
}