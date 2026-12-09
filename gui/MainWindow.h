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