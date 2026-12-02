#include "models/AttendanceStats.h"
#include <stdexcept>

void AttendanceStats::add(AttendanceStatus status)
{
    switch (status)
    {
        case AttendanceStatus::Present:
            present++;
            break;

        case AttendanceStatus::Absent:
            absent++;
            break;

        case AttendanceStatus::Late:
            late++;
            break;

        case AttendanceStatus::Excused:
            excused++;
            break;

        case AttendanceStatus::NotMarked:
            notMarked++;
            break;

        default:
            throw std::invalid_argument("Invalid status");
    }
}

int AttendanceStats::getTotal() const
{
    return present + absent + late +
           excused + notMarked;
}

std::optional<double> AttendanceStats::getRate() const
{
    int total = present + late + absent;

    if (total == 0)
    {
        return std::nullopt;
    }

    return static_cast<double>(present + late)
           / total * 100.0;
}