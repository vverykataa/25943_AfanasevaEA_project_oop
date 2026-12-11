#ifndef ATTENDANCE_STATUS_H
#define ATTENDANCE_STATUS_H

/**
 * @brief Possible attendance states.
 */
enum class AttendanceStatus
{
    Present,   ///< The student is present.
    Absent,    ///< The student is absent.
    Late,      ///< The student is late.
    Excused,   ///< The student has a valid reason for absence.
    NotMarked  ///< Attendance is not marked.
};

#endif