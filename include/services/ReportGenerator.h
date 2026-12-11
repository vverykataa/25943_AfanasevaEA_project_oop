#ifndef REPORT_GENERATOR_H
#define REPORT_GENERATOR_H
#include <string>
#include <vector>
#include <ostream>
#include "models/AttendanceStats.h"

/**
 * @brief Stores one row of a report.
 */
struct ReportRow
{
    std::string name;     ///< Name of the report item.
    AttendanceStats stats; ///< Attendance statistics.
};

/**
 * @brief Abstract base class for report generators.
 *
 * Saves reports to files.
 * Derived classes define the report format.
 */
class ReportGenerator
{
public:
    /**
     * @brief Saves a report to a file.
     * @param fileName Output file name.
     * @param rows Report data.
     * @throws std::runtime_error If the file cannot be
     * opened or saved.
     */
    void save(
        const std::string &fileName,
        const std::vector<ReportRow> &rows
    ) const;

    /**
     * @brief Writes a report to an output stream.
     *
     * This method is implemented by derived classes.
     *
     * @param out Output stream.
     * @param rows Report data.
     */
    virtual void write(
        std::ostream &out,
        const std::vector<ReportRow> &rows
    ) const = 0;

    /**
     * @brief Virtual destructor.
     */
    virtual ~ReportGenerator() = default;
};

#endif