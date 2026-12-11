#include "ReportsPage.h"
#include <QLabel>
#include <QFont>
#include <QPushButton>
#include <QComboBox>
#include <QTextBrowser>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QStringList>
#include <sstream>
#include <exception>
#include <vector>

namespace
{
    template <typename T>
    std::string findName(
        const std::vector<T> &items,
        int id)
    {
        for (const T &item : items)
        {
            if (item.getId() == id)
            {
                return item.getName();
            }
        }

        return "Unknown";
    }
}

ReportsPage::ReportsPage(
    IRepository &repository,
    QWidget *parent)
    : QWidget(parent),
      repository(repository),
      service(repository)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    layout->setContentsMargins(30, 30, 30, 30);
    layout->setSpacing(15);

    QLabel *title = new QLabel("Reports");

    QFont font = title->font();
    font.setPointSize(24);
    font.setBold(true);
    title->setFont(font);

    layout->addWidget(title);

    layout->addWidget(
        new QLabel("Create and save attendance reports"));

    QHBoxLayout *buttons = new QHBoxLayout;

    typeBox = new QComboBox;

    typeBox->addItems({"Students",
                       "Groups",
                       "Subjects",
                       "Lessons"});

    formatBox = new QComboBox;

    formatBox->addItems({"HTML",
                         "CSV"});

    QPushButton *refreshButton =
        new QPushButton("Refresh");

    saveButton = new QPushButton("Save report");

    saveButton->setEnabled(false);

    buttons->addWidget(new QLabel("Report type:"));
    buttons->addWidget(typeBox);

    buttons->addWidget(new QLabel("Format:"));
    buttons->addWidget(formatBox);

    buttons->addWidget(refreshButton);
    buttons->addWidget(saveButton);
    buttons->addStretch();

    layout->addLayout(buttons);

    countLabel = new QLabel("Rows: 0");

    layout->addWidget(countLabel);

    layout->addWidget(new QLabel("Report preview"));

    preview = new QTextBrowser;

    preview->setReadOnly(true);

    preview->setStyleSheet(
        "QTextBrowser {"
        "    background-color: #ffffff;"
        "    color: #202938;"
        "}");

    layout->addWidget(preview);

    connect(
        refreshButton,
        &QPushButton::clicked,
        this,
        &ReportsPage::refresh);

    connect(
        typeBox,
        &QComboBox::currentIndexChanged,
        this,
        [this](int)
        {
            refresh();
        });

    connect(
        saveButton,
        &QPushButton::clicked,
        this,
        &ReportsPage::saveReport);

    connect(
        formatBox,
        &QComboBox::currentIndexChanged,
        this,
        [this](int)
        {
            refresh();
        });
}

const ReportGenerator &
ReportsPage::selectedGenerator() const
{
    if (formatBox->currentText() == "HTML")
    {
        return htmlGenerator;
    }

    return generator;
}

void ReportsPage::refresh()
{
    rows.clear();

    preview->clear();

    countLabel->setText("Rows: 0");

    saveButton->setEnabled(false);

    try
    {
        switch (typeBox->currentIndex())
        {
        case 0:
        {
            for (const Student &student :
                 repository.getStudents())
            {
                rows.push_back({student.getName(),
                                service.getStudentStats(
                                    student.getId())});
            }

            break;
        }

        case 1:
        {
            for (const Group &group :
                 repository.getGroups())
            {
                rows.push_back({group.getName(),
                                service.getGroupStats(
                                    group.getId())});
            }

            break;
        }

        case 2:
        {
            for (const Subject &subject :
                 repository.getSubjects())
            {
                rows.push_back({subject.getName(),
                                service.getSubjectStats(
                                    subject.getId())});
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
                std::string name =
                    lesson.getDate() + " " +
                    lesson.getTime() + " | " +
                    findName(
                        subjects,
                        lesson.getSubjectId()) +
                    " | " +
                    findName(
                        groups,
                        lesson.getGroupId());

                rows.push_back({name,
                                service.getLessonStats(
                                    lesson.getId())});
            }

            break;
        }
        }

        std::ostringstream out;

        const ReportGenerator &report =
            selectedGenerator();

        report.write(out, rows);

        QString content =
            QString::fromStdString(out.str());

        if (formatBox->currentText() == "HTML")
        {
            preview->setHtml(content);
        }
        else
        {
            preview->setPlainText(content);
        }

        countLabel->setText(
            "Rows: " + QString::number(rows.size()));

        saveButton->setEnabled(!rows.empty());
    }

    catch (const std::exception &error)
    {
        rows.clear();

        QMessageBox::warning(
            this,
            "Error",
            QString::fromUtf8(error.what()));
    }
}

void ReportsPage::saveReport()
{
    if (rows.empty())
    {
        QMessageBox::warning(
            this,
            "Error",
            "No data to save");

        return;
    }

    bool html =
        formatBox->currentText() == "HTML";

    QFileDialog dialog(this);

    dialog.setWindowTitle("Save report");

    dialog.setAcceptMode(
        QFileDialog::AcceptSave);

    if (html)
    {
        dialog.setNameFilter(
            "HTML files (*.html)");

        dialog.setDefaultSuffix("html");

        dialog.selectFile(
            "attendance_report.html");
    }
    else
    {
        dialog.setNameFilter(
            "CSV files (*.csv)");

        dialog.setDefaultSuffix("csv");

        dialog.selectFile(
            "attendance_report.csv");
    }

    if (dialog.exec() != QDialog::Accepted)
    {
        return;
    }

    QString fileName =
        dialog.selectedFiles().first();

    if (fileName.isEmpty())
    {
        return;
    }

    try
    {
        const ReportGenerator &report =
            selectedGenerator();

        report.save(
            fileName.toStdString(),
            rows);

        QMessageBox::information(
            this,
            "Success",
            "Report saved");
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(
            this,
            "Error",
            QString::fromUtf8(error.what()));
    }
}