#ifndef HTML_REPORT_GENERATOR_H
#define HTML_REPORT_GENERATOR_H
#include "services/ReportGenerator.h"

class HtmlReportGenerator : public ReportGenerator
{
public:
    void write(
        std::ostream &out,
        const std::vector<ReportRow> &rows
    ) const override;
};

#endif