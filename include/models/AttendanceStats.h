#ifndef ATTENDANCE_STATS_H
#define ATTENDANCE_STATS_H
#include <optional>
#include "models/AttendanceStatus.h"

/**
 * @brief Stores and calculates attendance statistics.
 */
struct AttendanceStats
{
    int present = 0;   ///< Number of present records.
    int absent = 0;    ///< Number of absent records.
    int late = 0;      ///< Number of late records.
    int excused = 0;   ///< Number of excused records.
    int notMarked = 0; ///< Number of records without a marked status.

    /**
     * @brief Adds one attendance status to the statistics.
     * @param status Attendance status.
     * @throws std::invalid_argument If the status is invalid.
     */
    void add(AttendanceStatus status);

    /**
     * @brief Counts all attendance records.
     * @return Total number of records.
     */
    int getTotal() const;

    /**
     * @brief Calculates the attendance rate.
     *
     * Present and late records count as attendance.
     * Excused and not marked records are not used in the rate.
     *
     * @return Attendance rate in percent or no value
     * if there is no data for the rate.
     */
    std::optional<double> getRate() const;
};

#endif