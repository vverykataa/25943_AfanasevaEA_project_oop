#include "services/CsvReportGenerator.h"
#include <sstream>
#include <iomanip>
#include <locale>
#include <stdexcept>

namespace
{
    std::string escapeText(const std::string &text)
    {
        if (text.find_first_of(",\"\n\r") ==
            std::string::npos)
        {
            return text;
        }

        std::string result = "\"";

        for (char ch : text)
        {
            if (ch == '"')
            {
                result += "\"\"";
            }
            else
            {
                result += ch;
            }
        }

        result += "\"";

        return result;
    }
}

void CsvReportGenerator::write(
    std::ostream &out,
    const std::vector<ReportRow> &rows) const
{
    std::ostringstream text;

    text.imbue(std::locale::classic());

    text << "Name,Present,Absent,Late,"
         << "Excused,Not marked,Total,Rate (%)\n";

    text << std::fixed << std::setprecision(2);

    for (const ReportRow &row : rows)
    {
        const AttendanceStats &stats = row.stats;

        text << escapeText(row.name) << ","
             << stats.present << ","
             << stats.absent << ","
             << stats.late << ","
             << stats.excused << ","
             << stats.notMarked << ","
             << stats.getTotal() << ",";

        auto rate = stats.getRate();

        if (rate.has_value())
        {
            text << rate.value();
        }
        else
        {
            text << "No data";
        }

        text << "\n";
    }

    out << text.str();

    if (!out)
    {
        throw std::runtime_error("Cannot write report");
    }
}