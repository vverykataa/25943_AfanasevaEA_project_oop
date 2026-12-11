#include "PeoplePage.h"
#include <QLabel>
#include <QFont>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QVariant>
#include <vector>
#include <limits>
#include <stdexcept>

namespace
{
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
}

PeoplePage::PeoplePage(
    IRepository &repository,
    bool students,
    QWidget *parent)
    : QWidget(parent),
      repository(repository),
      service(repository),
      students(students)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    layout->setContentsMargins(30, 30, 30, 30);
    layout->setSpacing(15);

    QLabel *title = new QLabel(
        students ? "Students" : "Teachers"
    );

    QFont font = title->font();
    font.setPointSize(24);
    font.setBold(true);
    title->setFont(font);

    layout->addWidget(title);

    QHBoxLayout *buttons = new QHBoxLayout;

    QPushButton *addButton = new QPushButton("Add");
    QPushButton *editButton = new QPushButton("Edit");
    QPushButton *removeButton = new QPushButton("Remove");
    QPushButton *refreshButton = new QPushButton("Refresh");

    buttons->addWidget(addButton);
    buttons->addWidget(editButton);
    buttons->addWidget(removeButton);
    buttons->addWidget(refreshButton);
    buttons->addStretch();

    layout->addLayout(buttons);

    table = new QTableWidget;

    table->setColumnCount(3);

    table->setHorizontalHeaderLabels({
        "ID",
        "Name",
        students ? "Group" : "Department"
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

    connect(
        addButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            editPerson(false);
        }
    );

    connect(
        editButton,
        &QPushButton::clicked,
        this,
        [this]()
        {
            editPerson(true);
        }
    );

    connect(
        removeButton,
        &QPushButton::clicked,
        this,
        &PeoplePage::removePerson
    );

    connect(
        refreshButton,
        &QPushButton::clicked,
        this,
        &PeoplePage::refresh
    );
}

void PeoplePage::refresh()
{
    try
    {
        table->setRowCount(0);

        if (students)
        {
            auto groups = repository.getGroups();

            for (const Student &student :
                 repository.getStudents())
            {
                QString groupName = "Unknown";

                for (const Group &group : groups)
                {
                    if (group.getId() == student.getGroupId())
                    {
                        groupName = QString::fromStdString(
                            group.getName()
                        );

                        break;
                    }
                }

                int row = table->rowCount();
                table->insertRow(row);

                table->setItem(
                    row, 0,
                    new QTableWidgetItem(
                        QString::number(student.getId())
                    )
                );

                table->setItem(
                    row, 1,
                    new QTableWidgetItem(
                        QString::fromStdString(student.getName())
                    )
                );

                QTableWidgetItem *groupItem =
                    new QTableWidgetItem(groupName);

                groupItem->setData(
                    Qt::UserRole,
                    student.getGroupId()
                );

                table->setItem(row, 2, groupItem);
            }
        }
        else
        {
            for (const Teacher &teacher :
                 repository.getTeachers())
            {
                int row = table->rowCount();
                table->insertRow(row);

                table->setItem(
                    row, 0,
                    new QTableWidgetItem(
                        QString::number(teacher.getId())
                    )
                );

                table->setItem(
                    row, 1,
                    new QTableWidgetItem(
                        QString::fromStdString(teacher.getName())
                    )
                );

                table->setItem(
                    row, 2,
                    new QTableWidgetItem(
                        QString::fromStdString(
                            teacher.getDepartment()
                        )
                    )
                );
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

void PeoplePage::editPerson(bool editing)
{
    int row = table->currentRow();

    if (editing && table->selectedItems().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Error",
            "Select a person first"
        );

        return;
    }

    try
    {
        int id = 0;

        QDialog dialog(this);

        dialog.setWindowTitle(
            editing ? "Edit person" : "Add person"
        );

        dialog.setMinimumWidth(350);

        QFormLayout *form = new QFormLayout(&dialog);

        QLineEdit *nameEdit = new QLineEdit;

        form->addRow("Name:", nameEdit);

        QComboBox *groupBox = nullptr;
        QLineEdit *departmentEdit = nullptr;

        if (students)
        {
            auto groups = repository.getGroups();

            if (groups.empty())
            {
                QMessageBox::warning(
                    this,
                    "Error",
                    "Add a group first"
                );

                return;
            }

            groupBox = new QComboBox;

            for (const Group &group : groups)
            {
                groupBox->addItem(
                    QString::fromStdString(group.getName()),
                    group.getId()
                );
            }

            form->addRow("Group:", groupBox);
        }
        else
        {
            departmentEdit = new QLineEdit;

            form->addRow(
                "Department:",
                departmentEdit
            );
        }

        if (editing)
        {
            id = table->item(row, 0)->text().toInt();

            nameEdit->setText(
                table->item(row, 1)->text()
            );

            if (students)
            {
                int groupId = table->item(row, 2)
                    ->data(Qt::UserRole).toInt();

                groupBox->setCurrentIndex(
                    groupBox->findData(groupId)
                );
            }
            else
            {
                departmentEdit->setText(
                    table->item(row, 2)->text()
                );
            }
        }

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

        std::string name =
            nameEdit->text().trimmed().toStdString();

        if (students)
        {
            if (!editing)
            {
                id = nextId(repository.getStudents());
            }

            int groupId =
                groupBox->currentData().toInt();

            Student student(id, name, groupId);

            if (editing)
            {
                service.updateStudent(student);
            }
            else
            {
                service.addStudent(student);
            }
        }
        else
        {
            if (!editing)
            {
                id = nextId(repository.getTeachers());
            }

            std::string department =
                departmentEdit->text()
                    .trimmed().toStdString();

            Teacher teacher(id, name, department);

            if (editing)
            {
                service.updateTeacher(teacher);
            }
            else
            {
                service.addTeacher(teacher);
            }
        }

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

void PeoplePage::removePerson()
{
    if (table->selectedItems().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Error",
            "Select a person first"
        );

        return;
    }

    int row = table->currentRow();

    int id = table->item(row, 0)->text().toInt();

    auto answer = QMessageBox::question(
        this,
        "Remove",
        "Do you want to remove this person?",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );

    if (answer != QMessageBox::Yes)
    {
        return;
    }

    try
    {
        if (students)
        {
            service.removeStudent(id);
        }
        else
        {
            service.removeTeacher(id);
        }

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