#ifndef LESSONS_PAGE_H
#define LESSONS_PAGE_H
#include <QWidget>
#include "repositories/IRepository.h"
#include "services/AttendanceService.h"

class QTableWidget;

class LessonsPage : public QWidget
{
private:
    IRepository &repository;
    AttendanceService service;

    QTableWidget *table;

    void addLesson();

public:
    explicit LessonsPage(
        IRepository &repository,
        QWidget *parent = nullptr
    );

    void refresh();
};

#endif