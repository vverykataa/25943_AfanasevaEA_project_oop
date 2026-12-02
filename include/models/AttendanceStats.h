#ifndef ATTENDANCE_STATS_H
#define ATTENDANCE_STATS_H
#include <optional>
#include "models/AttendanceStatus.h"

struct AttendanceStats
{
    int present = 0;
    int absent = 0;
    int late = 0;
    int excused = 0;
    int notMarked = 0;

    void add(AttendanceStatus status);

    int getTotal() const;

    std::optional<double> getRate() const;
};

#endif