#include "MainWindow.h"
#include "PeoplePage.h"
#include "LessonsPage.h"
#include "AttendancePage.h"
#include "StatisticsPage.h"
#include "ReportsPage.h"
#include <QWidget>
#include <QLabel>
#include <QListWidget>
#include <QStackedWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QFont>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QInputDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <vector>
#include <limits>
#include <stdexcept>

namespace
{
    QLabel *createTitle(const QString &text)
    {
        QLabel *label = new QLabel(text);

        QFont font = label->font();
        font.setPointSize(24);
        font.setBold(true);

        label->setFont(font);

        return label;
    }

    template <typename T>
    int nextId(const std::vector<T> &items)
    {
        int maxId = 0;

        for (const T &item : items)
        {
            if (item.getId() > maxId)
            {
                maxId = item.getId();
            }
        }

        if (maxId == std::numeric_limits<int>::max())
        {
            throw std::runtime_error("No free ID");
        }

        return maxId + 1;
    }

    template <typename T>
    void fillTable(
        QTableWidget *table,
        const std::vector<T> &items)
    {
        table->setRowCount(0);

        for (const T &item : items)
        {
            int row = table->rowCount();

            table->insertRow(row);

            table->setItem(
                row, 0,
                new QTableWidgetItem(
                    QString::number(item.getId())));

            table->setItem(
                row, 1,
                new QTableWidgetItem(
                    QString::fromStdString(item.getName())));
        }
    }
}

MainWindow::MainWindow(
    IRepository &repository,
    QWidget *parent)
    : QMainWindow(parent),
      repository(repository),
      service(repository)
{
    setWindowTitle("Student Attendance System");

    resize(1100, 700);
    setMinimumSize(850, 550);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QHBoxLayout *layout = new QHBoxLayout(central);

    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    QWidget *sidebar = new QWidget;

    sidebar->setFixedWidth(220);
    sidebar->setObjectName("sidebar");

    sidebar->setStyleSheet(
        "QWidget#sidebar {"
        " background-color: #202938;"
        "}");

    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);

    sideLayout->setContentsMargins(12, 20, 12, 12);

    QLabel *appTitle = new QLabel(
        "Student Attendance");

    appTitle->setStyleSheet(
        "color: white;"
        "font-size: 17px;"
        "font-weight: bold;");

    sideLayout->addWidget(appTitle);

    sideLayout->addSpacing(20);

    navigation = new QListWidget;

    navigation->addItems({"Home",
                          "Students",
                          "Teachers",
                          "Groups",
                          "Subjects",
                          "Lessons",
                          "Attendance",
                          "Statistics",
                          "Reports"});

    navigation->setStyleSheet(
        "QListWidget {"
        " background-color: #202938;"
        " color: white;"
        " border: none;"
        " outline: none;"
        " font-size: 15px;"
        "}"
        "QListWidget::item {"
        " padding: 12px;"
        " border-radius: 6px;"
        "}"
        "QListWidget::item:selected {"
        " background-color: #3b5276;"
        " color: white;"
        "}"
        "QListWidget::item:hover:!selected {"
        " background-color: #303d50;"
        "}");

    sideLayout->addWidget(navigation);

    QLabel *version = new QLabel("Version 1.0");

    version->setStyleSheet(
        "color: #a0aec0;"
        "font-size: 12px;");

    sideLayout->addWidget(version);

    pages = new QStackedWidget;

    studentsPage = new PeoplePage(repository, true);
    teachersPage = new PeoplePage(repository, false);

    pages->addWidget(createHomePage());
    pages->addWidget(studentsPage);
    pages->addWidget(teachersPage);
    pages->addWidget(createDirectoryPage(true));
    pages->addWidget(createDirectoryPage(false));
    lessonsPage = new LessonsPage(repository);
    pages->addWidget(lessonsPage);
    attendancePage = new AttendancePage(repository);
    pages->addWidget(attendancePage);
    statisticsPage = new StatisticsPage(repository);
    pages->addWidget(statisticsPage);
    reportsPage = new ReportsPage(repository);
    pages->addWidget(reportsPage);
    layout->addWidget(sidebar);
    layout->addWidget(pages, 1);

    connect(
        navigation,
        &QListWidget::currentRowChanged,
        this,
        &MainWindow::openPage);

    navigation->setCurrentRow(0);
}

QWidget *MainWindow::createHomePage()
{
    QWidget *page = new QWidget;

    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(30, 30, 30, 30);
    layout->setSpacing(20);

    layout->addWidget(createTitle("Dashboard"));

    layout->addWidget(
        new QLabel("Welcome to the attendance system"));

    QGridLayout *grid = new QGridLayout;

    grid->setSpacing(15);

    const QString names[] = {
        "Students",
        "Teachers",
        "Groups",
        "Subjects",
        "Lessons"};

    for (int i = 0; i < 5; i++)
    {
        QFrame *card = new QFrame;

        card->setObjectName("statCard");

        card->setStyleSheet(
            "QFrame#statCard {"
            " border: 1px solid #a0aec0;"
            " border-radius: 10px;"
            "}");

        QVBoxLayout *cardLayout =
            new QVBoxLayout(card);

        cardLayout->setContentsMargins(
            20, 20, 20, 20);

        QLabel *name = new QLabel(names[i]);

        QLabel *value = new QLabel("0");

        QFont font = value->font();
        font.setPointSize(32);
        font.setBold(true);

        value->setFont(font);

        homeValues[i] = value;

        cardLayout->addWidget(name);
        cardLayout->addWidget(value);

        grid->addWidget(card, i / 2, i % 2);
    }

    layout->addLayout(grid);
    layout->addStretch();

    return page;
}

QWidget *MainWindow::createEmptyPage(
    const QString &name)
{
    QWidget *page = new QWidget;

    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(30, 30, 30, 30);

    layout->addWidget(createTitle(name));

    layout->addWidget(
        new QLabel("This page is not ready yet."));

    layout->addStretch();

    return page;
}

QWidget *MainWindow::createDirectoryPage(
    bool groups)
{
    QWidget *page = new QWidget;

    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(30, 30, 30, 30);
    layout->setSpacing(15);

    QString title = groups ? "Groups" : "Subjects";

    layout->addWidget(createTitle(title));

    QHBoxLayout *buttons = new QHBoxLayout;

    QPushButton *addButton = new QPushButton(
        groups ? "Add group" : "Add subject");

    QPushButton *refreshButton =
        new QPushButton("Refresh");

    buttons->addWidget(addButton);
    buttons->addWidget(refreshButton);
    buttons->addStretch();

    layout->addLayout(buttons);

    QTableWidget *table = new QTableWidget;

    table->setColumnCount(2);

    table->setHorizontalHeaderLabels({"ID",
                                      "Name"});

    table->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    table->setSelectionBehavior(
        QAbstractItemView::SelectRows);

    table->setSelectionMode(
        QAbstractItemView::SingleSelection);

    table->setAlternatingRowColors(true);

    table->verticalHeader()->setVisible(false);

    table->horizontalHeader()->setSectionResizeMode(
        0, QHeaderView::ResizeToContents);

    table->horizontalHeader()->setSectionResizeMode(
        1, QHeaderView::Stretch);

    layout->addWidget(table);

    if (groups)
    {
        groupsTable = table;
    }
    else
    {
        subjectsTable = table;
    }

    connect(
        addButton,
        &QPushButton::clicked,
        this,
        [this, groups]()
        {
            addDirectoryItem(groups);
        });

    connect(
        refreshButton,
        &QPushButton::clicked,
        this,
        [this, groups]()
        {
            openPage(groups ? 3 : 4);
        });

    return page;
}

void MainWindow::refreshHome()
{
    homeValues[0]->setText(
        QString::number(repository.getStudents().size()));

    homeValues[1]->setText(
        QString::number(repository.getTeachers().size()));

    homeValues[2]->setText(
        QString::number(repository.getGroups().size()));

    homeValues[3]->setText(
        QString::number(repository.getSubjects().size()));

    homeValues[4]->setText(
        QString::number(repository.getLessons().size()));
}

void MainWindow::refreshDirectory(bool groups)
{
    if (groups)
    {
        fillTable(
            groupsTable,
            repository.getGroups());
    }
    else
    {
        fillTable(
            subjectsTable,
            repository.getSubjects());
    }
}

void MainWindow::addDirectoryItem(bool groups)
{
    bool ok = false;

    QString name = QInputDialog::getText(
        this,
        groups ? "Add group" : "Add subject",
        "Name:",
        QLineEdit::Normal,
        QString(),
        &ok);

    if (!ok)
    {
        return;
    }

    try
    {
        if (groups)
        {
            int id = nextId(repository.getGroups());

            service.addGroup(
                Group(id, name.trimmed().toStdString()));
        }
        else
        {
            int id = nextId(repository.getSubjects());

            service.addSubject(
                Subject(id, name.trimmed().toStdString()));
        }

        refreshDirectory(groups);
        refreshHome();
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(
            this,
            "Error",
            QString::fromUtf8(error.what()));
    }
}

void MainWindow::openPage(int index)
{
    if (index < 0 || index >= pages->count())
    {
        return;
    }

    pages->setCurrentIndex(index);

    try
    {
        switch (index)
        {
        case 0:
            refreshHome();
            break;

        case 1:
            studentsPage->refresh();
            break;

        case 2:
            teachersPage->refresh();
            break;

        case 3:
            refreshDirectory(true);
            break;

        case 4:
            refreshDirectory(false);
            break;
        case 5:
            lessonsPage->refresh();
            break;
        case 6:
            attendancePage->refresh();
            break;
        case 7:
            statisticsPage->refresh();
            break;
        case 8:
            reportsPage->refresh();
            break;
        }
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(
            this,
            "Error",
            QString::fromUtf8(error.what()));
    }
}