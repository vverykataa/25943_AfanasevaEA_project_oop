#ifndef STATISTICS_PAGE_H
#define STATISTICS_PAGE_H
#include <QWidget>
#include "repositories/IRepository.h"
#include "services/StatisticsService.h"

class QComboBox;
class QTableWidget;

/**
 * @brief Page for showing attendance statistics.
 *
 * Shows statistics for students, groups,
 * subjects and lessons.
 */
class StatisticsPage : public QWidget
{
private:
    IRepository &repository;   ///< Data repository.
    StatisticsService service; ///< Statistics service.

    QComboBox *typeBox;   ///< Statistics type selection box.
    QTableWidget *table; ///< Statistics table.

    /**
     * @brief Adds one row to the statistics table.
     * @param id Item ID.
     * @param name Item name.
     * @param stats Attendance statistics.
     */
    void addRow(
        int id,
        const QString &name,
        const AttendanceStats &stats
    );

public:
    /**
     * @brief Creates the statistics page.
     * @param repository Data repository.
     * @param parent Parent widget.
     */
    explicit StatisticsPage(
        IRepository &repository,
        QWidget *parent = nullptr
    );

    /**
     * @brief Updates the statistics table.
     */
    void refresh();
};

#endif