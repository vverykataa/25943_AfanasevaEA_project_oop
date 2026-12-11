#ifndef STATISTICS_PAGE_H
#define STATISTICS_PAGE_H
#include <QWidget>
#include "repositories/IRepository.h"
#include "services/StatisticsService.h"

class QComboBox;
class QTableWidget;

class StatisticsPage : public QWidget
{
private:
    IRepository &repository;
    StatisticsService service;

    QComboBox *typeBox;
    QTableWidget *table;

    void addRow(
        int id,
        const QString &name,
        const AttendanceStats &stats
    );

public:
    explicit StatisticsPage(
        IRepository &repository,
        QWidget *parent = nullptr
    );

    void refresh();
};

#endif