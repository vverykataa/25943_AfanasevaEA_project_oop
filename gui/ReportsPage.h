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

class ReportsPage : public QWidget
{
private:
    IRepository &repository;
    StatisticsService service;

    CsvReportGenerator generator;
    HtmlReportGenerator htmlGenerator;

    QComboBox *typeBox;
    QComboBox *formatBox;

    QTextBrowser *preview;

    QPushButton *saveButton;
    QLabel *countLabel;

    std::vector<ReportRow> rows;

    const ReportGenerator &selectedGenerator() const;

    void saveReport();

public:
    explicit ReportsPage(
        IRepository &repository,
        QWidget *parent = nullptr
    );

    void refresh();
};

#endif