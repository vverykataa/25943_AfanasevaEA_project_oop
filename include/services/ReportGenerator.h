#ifndef REPORT_GENERATOR_H
#define REPORT_GENERATOR_H
#include <string>
#include <vector>
#include <ostream>
#include "models/AttendanceStats.h"

struct ReportRow
{
    std::string name;
    AttendanceStats stats;
};

class ReportGenerator
{
public:
    void save(
        const std::string &fileName,
        const std::vector<ReportRow> &rows
    ) const;

    virtual void write(
        std::ostream &out,
        const std::vector<ReportRow> &rows
    ) const = 0;

    virtual ~ReportGenerator() = default;
};

#endif