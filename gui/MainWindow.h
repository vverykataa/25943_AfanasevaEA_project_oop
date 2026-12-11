#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H
#include <QMainWindow>
#include <array>
#include "repositories/IRepository.h"
#include "services/AttendanceService.h"

class QListWidget;
class QStackedWidget;
class QLabel;
class QTableWidget;
class PeoplePage;
class LessonsPage;
class AttendancePage;
class StatisticsPage;
class ReportsPage;

class MainWindow : public QMainWindow
{
private:
    IRepository &repository;
    AttendanceService service;

    QListWidget *navigation;
    QStackedWidget *pages;

    std::array<QLabel *, 5> homeValues{};

    QTableWidget *groupsTable = nullptr;
    QTableWidget *subjectsTable = nullptr;

    QWidget *createHomePage();
    QWidget *createEmptyPage(const QString &name);
    QWidget *createDirectoryPage(bool groups);

    PeoplePage *studentsPage = nullptr;
    PeoplePage *teachersPage = nullptr;

    LessonsPage *lessonsPage = nullptr;

    AttendancePage *attendancePage = nullptr;

    StatisticsPage *statisticsPage = nullptr;

    ReportsPage *reportsPage = nullptr;

    void refreshHome();
    void refreshDirectory(bool groups);
    void addDirectoryItem(bool groups);
    void openPage(int index);

public:
    explicit MainWindow(
        IRepository &repository,
        QWidget *parent = nullptr
    );
};

#endif