#ifndef CSV_REPORT_GENERATOR_H
#define CSV_REPORT_GENERATOR_H
#include "services/ReportGenerator.h"

/**
 * @brief Creates reports in CSV format.
 *
 * Uses commas to separate values.
 * Inherits from ReportGenerator.
 */
class CsvReportGenerator : public ReportGenerator
{
public:
    /**
     * @brief Writes a CSV report to an output stream.
     * @param out Output stream.
     * @param rows Report data.
     */
    void write(
        std::ostream &out,
        const std::vector<ReportRow> &rows
    ) const override;
};

#endif