#ifndef CSV_REPORT_GENERATOR_H
#define CSV_REPORT_GENERATOR_H
#include "services/ReportGenerator.h"

class CsvReportGenerator : public ReportGenerator
{
public:
    void write(
        std::ostream &out,
        const std::vector<ReportRow> &rows
    ) const override;
};

#endif