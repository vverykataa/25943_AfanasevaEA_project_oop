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

/**
 * @brief Main window of the application.
 *
 * Contains the navigation menu and all application pages.
 */
class MainWindow : public QMainWindow
{
private:
    IRepository &repository;   ///< Data repository.
    AttendanceService service; ///< Attendance service.

    QListWidget *navigation;   ///< Navigation menu.
    QStackedWidget *pages;      ///< Application pages.

    std::array<QLabel *, 5> homeValues{}; ///< Home page counters.

    QTableWidget *groupsTable = nullptr;   ///< Groups table.
    QTableWidget *subjectsTable = nullptr; ///< Subjects table.

    /**
     * @brief Creates the home page.
     * @return Home page widget.
     */
    QWidget *createHomePage();

    /**
     * @brief Creates an empty page.
     * @param name Page name.
     * @return Empty page widget.
     */
    QWidget *createEmptyPage(const QString &name);

    /**
     * @brief Creates a page for groups or subjects.
     * @param groups True for groups, false for subjects.
     * @return Page widget.
     */
    QWidget *createDirectoryPage(bool groups);

    PeoplePage *studentsPage = nullptr; ///< Students page.
    PeoplePage *teachersPage = nullptr; ///< Teachers page.

    LessonsPage *lessonsPage = nullptr; ///< Lessons page.

    AttendancePage *attendancePage = nullptr; ///< Attendance page.

    StatisticsPage *statisticsPage = nullptr; ///< Statistics page.

    ReportsPage *reportsPage = nullptr; ///< Reports page.

    /**
     * @brief Updates the counters on the home page.
     */
    void refreshHome();

    /**
     * @brief Updates the groups or subjects table.
     * @param groups True for groups, false for subjects.
     */
    void refreshDirectory(bool groups);

    /**
     * @brief Adds a group or a subject.
     * @param groups True for groups, false for subjects.
     */
    void addDirectoryItem(bool groups);

    /**
     * @brief Opens the selected page.
     * @param index Page index.
     */
    void openPage(int index);

public:
    /**
     * @brief Creates the main window.
     * @param repository Data repository.
     * @param parent Parent widget.
     */
    explicit MainWindow(
        IRepository &repository,
        QWidget *parent = nullptr
    );
};

#endif