#ifndef ATTENDANCE_PAGE_H
#define ATTENDANCE_PAGE_H
#include <QWidget>
#include "repositories/IRepository.h"
#include "services/AttendanceService.h"

class QComboBox;
class QTableWidget;

/**
 * @brief Page for marking student attendance.
 *
 * Allows the user to select a lesson and change
 * the attendance status of a student.
 */
class AttendancePage : public QWidget
{
private:
    IRepository &repository;   ///< Data repository.
    AttendanceService service; ///< Attendance service.

    QComboBox *lessonBox; ///< Lesson selection box.
    QTableWidget *table;  ///< Attendance table.
    QComboBox *statusBox; ///< Attendance status selection box.

    /**
     * @brief Updates attendance for the selected lesson.
     */
    void refreshAttendance();

    /**
     * @brief Saves the selected attendance status.
     */
    void saveStatus();

public:
    /**
     * @brief Creates the attendance page.
     * @param repository Data repository.
     * @param parent Parent widget.
     */
    explicit AttendancePage(
        IRepository &repository,
        QWidget *parent = nullptr
    );

    /**
     * @brief Updates the lesson list and attendance table.
     */
    void refresh();
};

#endif