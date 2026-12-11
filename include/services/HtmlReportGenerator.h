#ifndef HTML_REPORT_GENERATOR_H
#define HTML_REPORT_GENERATOR_H
#include "services/ReportGenerator.h"

/**
 * @brief Creates reports in HTML format.
 *
 * Shows attendance data in a table.
 * Inherits from ReportGenerator.
 */
class HtmlReportGenerator : public ReportGenerator
{
public:
    /**
     * @brief Writes an HTML report to an output stream.
     * @param out Output stream.
     * @param rows Report data.
     */
    void write(
        std::ostream &out,
        const std::vector<ReportRow> &rows
    ) const override;
};

#endif