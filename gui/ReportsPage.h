#ifndef REPORTS_PAGE_H
#define REPORTS_PAGE_H
#include <QWidget>
#include <vector>
#include "repositories/IRepository.h"
#include "services/StatisticsService.h"
#include "services/CsvReportGenerator.h"

class QComboBox;
class QPlainTextEdit;
class QPushButton;
class QLabel;

class ReportsPage : public QWidget
{
private:
    IRepository &repository;
    StatisticsService service;
    CsvReportGenerator generator;

    QComboBox *typeBox;
    QPlainTextEdit *preview;
    QPushButton *saveButton;
    QLabel *countLabel;

    std::vector<ReportRow> rows;

    void saveReport();

public:
    explicit ReportsPage(
        IRepository &repository,
        QWidget *parent = nullptr
    );

    void refresh();
};

#endif