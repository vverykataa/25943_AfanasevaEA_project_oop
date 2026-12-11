#ifndef PEOPLE_PAGE_H
#define PEOPLE_PAGE_H
#include <QWidget>
#include "repositories/IRepository.h"
#include "services/AttendanceService.h"

class QTableWidget;

class PeoplePage : public QWidget
{
private:
    IRepository &repository;
    AttendanceService service;

    bool students;
    QTableWidget *table;

    void editPerson(bool editing);
    void removePerson();

public:
    PeoplePage(
        IRepository &repository,
        bool students,
        QWidget *parent = nullptr
    );

    void refresh();
};

#endif