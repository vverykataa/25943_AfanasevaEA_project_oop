#include "StatisticsPage.h"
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
#include <vector>
#include <exception>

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
}

StatisticsPage::StatisticsPage(
    IRepository &repository,
    QWidget *parent)
    : QWidget(parent),
      repository(repository),
      service(repository)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    layout->setContentsMargins(30, 30, 30, 30);
    layout->setSpacing(15);

    QLabel *title = new QLabel("Statistics");

    QFont font = title->font();
    font.setPointSize(24);
    font.setBold(true);
    title->setFont(font);

    layout->addWidget(title);

    QHBoxLayout *filterLayout = new QHBoxLayout;

    typeBox = new QComboBox;

    typeBox->addItems({
        "Students",
        "Groups",
        "Subjects",
        "Lessons"
    });

    QPushButton *refreshButton =
        new QPushButton("Refresh");

    filterLayout->addWidget(new QLabel("Show by:"));
    filterLayout->addWidget(typeBox);
    filterLayout->addWidget(refreshButton);
    filterLayout->addStretch();

    layout->addLayout(filterLayout);

    table = new QTableWidget;

    table->setColumnCount(9);

    table->setHorizontalHeaderLabels({
        "ID",
        "Name",
        "Present",
        "Absent",
        "Late",
        "Excused",
        "Not marked",
        "Total",
        "Rate"
    });

    table->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );

    table->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );

    table->setAlternatingRowColors(true);

    table->verticalHeader()->setVisible(false);

    table->horizontalHeader()->setSectionResizeMode(
        QHeaderView::ResizeToContents
    );

    table->horizontalHeader()->setSectionResizeMode(
        1, QHeaderView::Stretch
    );

    layout->addWidget(table);

    layout->addWidget(
        new QLabel(
            "Rate = (Present + Late) / "
            "(Present + Late + Absent) * 100%"
        )
    );

    connect(
        refreshButton,
        &QPushButton::clicked,
        this,
        &StatisticsPage::refresh
    );

    connect(
        typeBox,
        &QComboBox::currentIndexChanged,
        this,
        [this](int)
        {
            refresh();
        }
    );
}

void StatisticsPage::addRow(
    int id,
    const QString &name,
    const AttendanceStats &stats)
{
    int row = table->rowCount();

    table->insertRow(row);

    auto rate = stats.getRate();

    QString rateText = "N/A";

    if (rate.has_value())
    {
        rateText =
            QString::number(rate.value(), 'f', 1)
            + "%";
    }

    const QString values[] = {
        QString::number(id),
        name,
        QString::number(stats.present),
        QString::number(stats.absent),
        QString::number(stats.late),
        QString::number(stats.excused),
        QString::number(stats.notMarked),
        QString::number(stats.getTotal()),
        rateText
    };

    for (int i = 0; i < 9; i++)
    {
        table->setItem(
            row,
            i,
            new QTableWidgetItem(values[i])
        );
    }
}

void StatisticsPage::refresh()
{
    try
    {
        table->setRowCount(0);

        switch (typeBox->currentIndex())
        {
            case 0:
            {
                for (const Student &student :
                     repository.getStudents())
                {
                    addRow(
                        student.getId(),
                        QString::fromStdString(
                            student.getName()
                        ),
                        service.getStudentStats(
                            student.getId()
                        )
                    );
                }

                break;
            }

            case 1:
            {
                for (const Group &group :
                     repository.getGroups())
                {
                    addRow(
                        group.getId(),
                        QString::fromStdString(
                            group.getName()
                        ),
                        service.getGroupStats(
                            group.getId()
                        )
                    );
                }

                break;
            }

            case 2:
            {
                for (const Subject &subject :
                     repository.getSubjects())
                {
                    addRow(
                        subject.getId(),
                        QString::fromStdString(
                            subject.getName()
                        ),
                        service.getSubjectStats(
                            subject.getId()
                        )
                    );
                }

                break;
            }

            case 3:
            {
                auto groups = repository.getGroups();
                auto subjects = repository.getSubjects();

                for (const Lesson &lesson :
                     repository.getLessons())
                {
                    QString name =
                        QString::fromStdString(
                            lesson.getDate()
                        ) +
                        " " +
                        QString::fromStdString(
                            lesson.getTime()
                        ) +
                        " | " +
                        findName(
                            subjects,
                            lesson.getSubjectId()
                        ) +
                        " | " +
                        findName(
                            groups,
                            lesson.getGroupId()
                        );

                    addRow(
                        lesson.getId(),
                        name,
                        service.getLessonStats(
                            lesson.getId()
                        )
                    );
                }

                break;
            }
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