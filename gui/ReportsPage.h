#ifndef REPORTS_PAGE_H
#define REPORTS_PAGE_H
#include <QWidget>
#include <vector>
#include "repositories/IRepository.h"
#include "services/StatisticsService.h"
#include "services/CsvReportGenerator.h"
#include "services/HtmlReportGenerator.h"

class QComboBox;
class QTextBrowser;
class QPushButton;
class QLabel;

/**
 * @brief Page for creating attendance reports.
 *
 * Allows the user to view and save reports
 * in CSV and HTML formats.
 */
class ReportsPage : public QWidget
{
private:
    IRepository &repository;   ///< Data repository.
    StatisticsService service; ///< Statistics service.

    CsvReportGenerator generator;      ///< CSV report generator.
    HtmlReportGenerator htmlGenerator; ///< HTML report generator.

    QComboBox *typeBox;   ///< Report type selection box.
    QComboBox *formatBox; ///< Report format selection box.

    QTextBrowser *preview; ///< Report preview.

    QPushButton *saveButton; ///< Button for saving reports.
    QLabel *countLabel;      ///< Number of report rows.

    std::vector<ReportRow> rows; ///< Report data.

    /**
     * @brief Selects a report generator.
     * @return Generator for the selected format.
     */
    const ReportGenerator &selectedGenerator() const;

    /**
     * @brief Saves the report to a file.
     */
    void saveReport();

public:
    /**
     * @brief Creates the reports page.
     * @param repository Data repository.
     * @param parent Parent widget.
     */
    explicit ReportsPage(
        IRepository &repository,
        QWidget *parent = nullptr
    );

    /**
     * @brief Updates the report data and preview.
     */
    void refresh();
};

#endif