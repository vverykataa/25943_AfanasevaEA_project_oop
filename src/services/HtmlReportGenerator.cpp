#include "services/HtmlReportGenerator.h"
#include <sstream>
#include <iomanip>
#include <locale>
#include <stdexcept>

namespace
{
    std::string escapeText(const std::string &text)
    {
        std::string result;

        for (char ch : text)
        {
            switch (ch)
            {
                case '&':
                    result += "&amp;";
                    break;

                case '<':
                    result += "&lt;";
                    break;

                case '>':
                    result += "&gt;";
                    break;

                case '"':
                    result += "&quot;";
                    break;

                case '\'':
                    result += "&#39;";
                    break;

                default:
                    result += ch;
            }
        }

        return result;
    }
}

void HtmlReportGenerator::write(
    std::ostream &out,
    const std::vector<ReportRow> &rows) const
{
    std::ostringstream text;

    text.imbue(std::locale::classic());

    text << "<!DOCTYPE html>\n"
         << "<html lang=\"en\">\n"
         << "<head>\n"
         << "<meta charset=\"UTF-8\">\n"
         << "<title>Attendance Report</title>\n"
         << "<style>\n"
         << "body { font-family: Arial, sans-serif; "
         << "margin: 30px; color: #202938; }\n"
         << "table { border-collapse: collapse; "
         << "width: 100%; }\n"
         << "th, td { border: 1px solid #cccccc; "
         << "padding: 12px; text-align: center; }\n"
         << "th { background: #202938; color: white; }\n"
         << "td:first-child { text-align: left; }\n"
         << "tr:nth-child(even) { background: #f0f3f7; }\n"
         << "</style>\n"
         << "</head>\n"
         << "<body>\n"
         << "<h1>Attendance Report</h1>\n"
         << "<p>Total rows: " << rows.size() << "</p>\n";

    text << "<table>\n"
         << "<thead>\n"
         << "<tr>"
         << "<th>Name</th>"
         << "<th>Present</th>"
         << "<th>Absent</th>"
         << "<th>Late</th>"
         << "<th>Excused</th>"
         << "<th>Not marked</th>"
         << "<th>Total</th>"
         << "<th>Rate</th>"
         << "</tr>\n"
         << "</thead>\n"
         << "<tbody>\n";

    text << std::fixed << std::setprecision(2);

    for (const ReportRow &row : rows)
    {
        const AttendanceStats &stats = row.stats;

        text << "<tr>"
             << "<td>" << escapeText(row.name) << "</td>"
             << "<td>" << stats.present << "</td>"
             << "<td>" << stats.absent << "</td>"
             << "<td>" << stats.late << "</td>"
             << "<td>" << stats.excused << "</td>"
             << "<td>" << stats.notMarked << "</td>"
             << "<td>" << stats.getTotal() << "</td>"
             << "<td>";

        auto rate = stats.getRate();

        if (rate.has_value())
        {
            text << rate.value() << "%";
        }
        else
        {
            text << "No data";
        }

        text << "</td></tr>\n";
    }

    text << "</tbody>\n"
         << "</table>\n"
         << "</body>\n"
         << "</html>\n";

    out << text.str();

    if (!out)
    {
        throw std::runtime_error("Cannot write report");
    }
}