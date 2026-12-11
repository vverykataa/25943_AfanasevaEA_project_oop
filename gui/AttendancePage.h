#ifndef ATTENDANCE_PAGE_H
#define ATTENDANCE_PAGE_H
#include <QWidget>
#include "repositories/IRepository.h"
#include "services/AttendanceService.h"

class QComboBox;
class QTableWidget;

class AttendancePage : public QWidget
{
private:
    IRepository &repository;
    AttendanceService service;

    QComboBox *lessonBox;
    QTableWidget *table;
    QComboBox *statusBox;

    void refreshAttendance();
    void saveStatus();

public:
    explicit AttendancePage(
        IRepository &repository,
        QWidget *parent = nullptr
    );

    void refresh();
};

#endif