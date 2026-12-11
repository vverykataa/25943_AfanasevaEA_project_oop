#include "AttendancePage.h"
#include <QLabel>
#include <QFont>
#include <QPushButton>
#include <QComboBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QSignalBlocker>
#include <QVariant>
#include <vector>

namespace
{
    template <typename T>
    QString findName(
        const std::vector<T> &items,
        int id)
    {
        for (const T &item : items)
        {
            if (item.getId() == id)
            {
                return QString::fromStdString(
                    item.getName()
                );
            }
        }

        return "Unknown";
    }

    QString statusText(AttendanceStatus status)
    {
        switch (status)
        {
            case AttendanceStatus::Present:
                return "Present";

            case AttendanceStatus::Absent:
                return "Absent";

            case AttendanceStatus::Late:
                return "Late";

            case AttendanceStatus::Excused:
                return "Excused";

            case AttendanceStatus::NotMarked:
                return "Not marked";
        }

        return "Unknown";
    }
}

AttendancePage::AttendancePage(
    IRepository &repository,
    QWidget *parent)
    : QWidget(parent),
      repository(repository),
      service(repository)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    layout->setContentsMargins(30, 30, 30, 30);
    layout->setSpacing(15);

    QLabel *title = new QLabel("Attendance");

    QFont font = title->font();
    font.setPointSize(24);
    font.setBold(true);
    title->setFont(font);

    layout->addWidget(title);

    QHBoxLayout *lessonLayout = new QHBoxLayout;

    lessonBox = new QComboBox;

    QPushButton *refreshButton =
        new QPushButton("Refresh");

    lessonLayout->addWidget(new QLabel("Lesson:"));
    lessonLayout->addWidget(lessonBox, 1);
    lessonLayout->addWidget(refreshButton);

    layout->addLayout(lessonLayout);

    table = new QTableWidget;

    table->setColumnCount(3);

    table->setHorizontalHeaderLabels({
        "Student ID",
        "Name",
        "Status"
    });

    table->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );

    table->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );

    table->setSelectionMode(
        QAbstractItemView::SingleSelection
    );

    table->setAlternatingRowColors(true);

    table->verticalHeader()->setVisible(false);

    table->horizontalHeader()->setSectionResizeMode(
        0, QHeaderView::ResizeToContents
    );

    table->horizontalHeader()->setSectionResizeMode(
        1, QHeaderView::Stretch
    );

    table->horizontalHeader()->setSectionResizeMode(
        2, QHeaderView::Stretch
    );

    layout->addWidget(table);

    QHBoxLayout *statusLayout = new QHBoxLayout;

    statusBox = new QComboBox;

    statusBox->addItem(
        "Not marked",
        static_cast<int>(AttendanceStatus::NotMarked)
    );

    statusBox->addItem(
        "Present",
        static_cast<int>(AttendanceStatus::Present)
    );

    statusBox->addItem(
        "Absent",
        static_cast<int>(AttendanceStatus::Absent)
    );

    statusBox->addItem(
        "Late",
        static_cast<int>(AttendanceStatus::Late)
    );

    statusBox->addItem(
        "Excused",
        static_cast<int>(AttendanceStatus::Excused)
    );

    QPushButton *saveButton =
        new QPushButton("Save status");

    statusLayout->addWidget(new QLabel("Status:"));
    statusLayout->addWidget(statusBox);
    statusLayout->addWidget(saveButton);
    statusLayout->addStretch();

    layout->addLayout(statusLayout);

    connect(
        refreshButton,
        &QPushButton::clicked,
        this,
        &AttendancePage::refresh
    );

    connect(
        lessonBox,
        &QComboBox::currentIndexChanged,
        this,
        [this](int)
        {
            refreshAttendance();
        }
    );

    connect(
        table,
        &QTableWidget::currentCellChanged,
        this,
        [this](int row, int, int, int)
        {
            if (row >= 0 && table->item(row, 2))
            {
                int status = table->item(row, 2)
                    ->data(Qt::UserRole).toInt();

                statusBox->setCurrentIndex(
                    statusBox->findData(status)
                );
            }
        }
    );

    connect(
        saveButton,
        &QPushButton::clicked,
        this,
        &AttendancePage::saveStatus
    );
}

void AttendancePage::refresh()
{
    try
    {
        int oldLessonId =
            lessonBox->currentData().toInt();

        auto lessons = repository.getLessons();
        auto groups = repository.getGroups();
        auto subjects = repository.getSubjects();

        {
            QSignalBlocker blocker(lessonBox);

            lessonBox->clear();

            for (const Lesson &lesson : lessons)
            {
                QString text =
                    QString::number(lesson.getId()) +
                    " | " +
                    QString::fromStdString(lesson.getDate()) +
                    " " +
                    QString::fromStdString(lesson.getTime()) +
                    " | " +
                    findName(subjects, lesson.getSubjectId()) +
                    " | " +
                    findName(groups, lesson.getGroupId());

                lessonBox->addItem(
                    text,
                    lesson.getId()
                );
            }

            int index =
                lessonBox->findData(oldLessonId);

            if (index >= 0)
            {
                lessonBox->setCurrentIndex(index);
            }
        }

        refreshAttendance();
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(
            this,
            "Error",
            QString::fromUtf8(error.what())
        );
    }
}

void AttendancePage::refreshAttendance()
{
    table->setRowCount(0);

    statusBox->setCurrentIndex(0);

    if (lessonBox->currentIndex() < 0)
    {
        return;
    }

    try
    {
        int lessonId =
            lessonBox->currentData().toInt();

        auto students = repository.getStudents();

        auto records =
            service.getLessonAttendance(lessonId);

        for (const AttendanceRecord &record : records)
        {
            int row = table->rowCount();

            table->insertRow(row);

            table->setItem(
                row, 0,
                new QTableWidgetItem(
                    QString::number(record.getStudentId())
                )
            );

            table->setItem(
                row, 1,
                new QTableWidgetItem(
                    findName(students, record.getStudentId())
                )
            );

            QTableWidgetItem *statusItem =
                new QTableWidgetItem(
                    statusText(record.getStatus())
                );

            statusItem->setData(
                Qt::UserRole,
                static_cast<int>(record.getStatus())
            );

            table->setItem(row, 2, statusItem);
        }
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(
            this,
            "Error",
            QString::fromUtf8(error.what())
        );
    }
}

void AttendancePage::saveStatus()
{
    if (lessonBox->currentIndex() < 0)
    {
        QMessageBox::warning(
            this,
            "Error",
            "Select a lesson first"
        );

        return;
    }

    if (table->selectedItems().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Error",
            "Select a student first"
        );

        return;
    }

    try
    {
        int row = table->currentRow();

        int studentId =
            table->item(row, 0)->text().toInt();

        int lessonId =
            lessonBox->currentData().toInt();

        AttendanceStatus status =
            static_cast<AttendanceStatus>(
                statusBox->currentData().toInt()
            );

        int oldStatus = table->item(row, 2)
            ->data(Qt::UserRole).toInt();

        if (oldStatus == static_cast<int>(status))
        {
            return;
        }

        service.markAttendance(
            studentId,
            lessonId,
            status
        );

        refreshAttendance();
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(
            this,
            "Error",
            QString::fromUtf8(error.what())
        );
    }
}