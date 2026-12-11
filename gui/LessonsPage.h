#ifndef LESSONS_PAGE_H
#define LESSONS_PAGE_H
#include <QWidget>
#include "repositories/IRepository.h"
#include "services/AttendanceService.h"

class QTableWidget;

/**
 * @brief Page for managing lessons.
 *
 * Allows the user to add and view lessons.
 */
class LessonsPage : public QWidget
{
private:
    IRepository &repository;   ///< Data repository.
    AttendanceService service; ///< Attendance service.

    QTableWidget *table; ///< Lessons table.

    /**
     * @brief Opens a form to add a lesson.
     */
    void addLesson();

public:
    /**
     * @brief Creates the lessons page.
     * @param repository Data repository.
     * @param parent Parent widget.
     */
    explicit LessonsPage(
        IRepository &repository,
        QWidget *parent = nullptr
    );

    /**
     * @brief Updates the lessons table.
     */
    void refresh();
};

#endif