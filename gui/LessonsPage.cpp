#include "LessonsPage.h"
#include <QLabel>
#include <QFont>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QComboBox>
#include <QDateEdit>
#include <QTimeEdit>
#include <QDate>
#include <QTime>
#include <QDialog>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QVariant>
#include <limits>
#include <stdexcept>
#include <vector>

namespace
{
    int nextId(const std::vector<Lesson> &lessons)
    {
        int maxId = 0;

        for (const Lesson &lesson : lessons)
        {
            if (lesson.getId() > maxId)
            {
                maxId = lesson.getId();
            }
        }

        if (maxId == std::numeric_limits<int>::max())
        {
            throw std::runtime_error("No free ID");
        }

        return maxId + 1;
    }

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

    template <typename T>
    void fillComboBox(
        QComboBox *box,
        const std::vector<T> &items)
    {
        for (const T &item : items)
        {
            box->addItem(
                QString::fromStdString(item.getName()),
                item.getId()
            );
        }
    }
}

LessonsPage::LessonsPage(
    IRepository &repository,
    QWidget *parent)
    : QWidget(parent),
      repository(repository),
      service(repository)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    layout->setContentsMargins(30, 30, 30, 30);
    layout->setSpacing(15);

    QLabel *title = new QLabel("Lessons");

    QFont font = title->font();
    font.setPointSize(24);
    font.setBold(true);
    title->setFont(font);

    layout->addWidget(title);

    QHBoxLayout *buttons = new QHBoxLayout;

    QPushButton *addButton =
        new QPushButton("Add lesson");

    QPushButton *refreshButton =
        new QPushButton("Refresh");

    buttons->addWidget(addButton);
    buttons->addWidget(refreshButton);
    buttons->addStretch();

    layout->addLayout(buttons);

    table = new QTableWidget;

    table->setColumnCount(6);

    table->setHorizontalHeaderLabels({
        "ID",
        "Date",
        "Time",
        "Group",
        "Subject",
        "Teacher"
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

    for (int i = 0; i < 3; i++)
    {
        table->horizontalHeader()->setSectionResizeMode(
            i, QHeaderView::ResizeToContents
        );
    }

    for (int i = 3; i < 6; i++)
    {
        table->horizontalHeader()->setSectionResizeMode(
            i, QHeaderView::Stretch
        );
    }

    layout->addWidget(table);

    connect(
        addButton,
        &QPushButton::clicked,
        this,
        &LessonsPage::addLesson
    );

    connect(
        refreshButton,
        &QPushButton::clicked,
        this,
        &LessonsPage::refresh
    );
}

void LessonsPage::refresh()
{
    try
    {
        auto lessons = repository.getLessons();
        auto groups = repository.getGroups();
        auto subjects = repository.getSubjects();
        auto teachers = repository.getTeachers();

        table->setRowCount(0);

        for (const Lesson &lesson : lessons)
        {
            int row = table->rowCount();

            table->insertRow(row);

            table->setItem(
                row, 0,
                new QTableWidgetItem(
                    QString::number(lesson.getId())
                )
            );

            table->setItem(
                row, 1,
                new QTableWidgetItem(
                    QString::fromStdString(
                        lesson.getDate()
                    )
                )
            );

            table->setItem(
                row, 2,
                new QTableWidgetItem(
                    QString::fromStdString(
                        lesson.getTime()
                    )
                )
            );

            table->setItem(
                row, 3,
                new QTableWidgetItem(
                    findName(groups, lesson.getGroupId())
                )
            );

            table->setItem(
                row, 4,
                new QTableWidgetItem(
                    findName(subjects, lesson.getSubjectId())
                )
            );

            table->setItem(
                row, 5,
                new QTableWidgetItem(
                    findName(teachers, lesson.getTeacherId())
                )
            );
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

void LessonsPage::addLesson()
{
    try
    {
        auto groups = repository.getGroups();
        auto subjects = repository.getSubjects();
        auto teachers = repository.getTeachers();

        if (groups.empty() ||
            subjects.empty() ||
            teachers.empty())
        {
            QMessageBox::warning(
                this,
                "Error",
                "Add a group, subject and teacher first"
            );

            return;
        }

        QDialog dialog(this);

        dialog.setWindowTitle("Add lesson");
        dialog.setMinimumWidth(400);

        QFormLayout *form = new QFormLayout(&dialog);

        QDateEdit *dateEdit =
            new QDateEdit(QDate::currentDate());

        dateEdit->setDisplayFormat("yyyy-MM-dd");
        dateEdit->setCalendarPopup(true);

        QTimeEdit *timeEdit =
            new QTimeEdit(QTime(9, 0));

        timeEdit->setDisplayFormat("HH:mm");

        QComboBox *groupBox = new QComboBox;
        QComboBox *subjectBox = new QComboBox;
        QComboBox *teacherBox = new QComboBox;

        fillComboBox(groupBox, groups);
        fillComboBox(subjectBox, subjects);
        fillComboBox(teacherBox, teachers);

        form->addRow("Date:", dateEdit);
        form->addRow("Time:", timeEdit);
        form->addRow("Group:", groupBox);
        form->addRow("Subject:", subjectBox);
        form->addRow("Teacher:", teacherBox);

        QDialogButtonBox *buttons =
            new QDialogButtonBox(
                QDialogButtonBox::Save |
                QDialogButtonBox::Cancel
            );

        form->addRow(buttons);

        connect(
            buttons,
            &QDialogButtonBox::accepted,
            &dialog,
            &QDialog::accept
        );

        connect(
            buttons,
            &QDialogButtonBox::rejected,
            &dialog,
            &QDialog::reject
        );

        if (dialog.exec() != QDialog::Accepted)
        {
            return;
        }

        int id = nextId(repository.getLessons());

        std::string date =
            dateEdit->date()
                .toString("yyyy-MM-dd")
                .toStdString();

        std::string time =
            timeEdit->time()
                .toString("HH:mm")
                .toStdString();

        int groupId =
            groupBox->currentData().toInt();

        int subjectId =
            subjectBox->currentData().toInt();

        int teacherId =
            teacherBox->currentData().toInt();

        Lesson lesson(
            id,
            date,
            time,
            groupId,
            subjectId,
            teacherId
        );

        service.addLesson(lesson);

        refresh();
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