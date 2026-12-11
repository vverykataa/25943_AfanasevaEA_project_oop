#ifndef PEOPLE_PAGE_H
#define PEOPLE_PAGE_H
#include <QWidget>
#include "repositories/IRepository.h"
#include "services/AttendanceService.h"

class QTableWidget;

/**
 * @brief Page for managing students and teachers.
 *
 * Allows the user to add, edit and remove people.
 */
class PeoplePage : public QWidget
{
private:
    IRepository &repository;   ///< Data repository.
    AttendanceService service; ///< Attendance service.

    bool students;       ///< True for students, false for teachers.
    QTableWidget *table; ///< Table with people.

    /**
     * @brief Opens a form to add or edit a person.
     * @param editing True to edit, false to add.
     */
    void editPerson(bool editing);

    /**
     * @brief Removes the selected person.
     */
    void removePerson();

public:
    /**
     * @brief Creates a people page.
     * @param repository Data repository.
     * @param students True for students, false for teachers.
     * @param parent Parent widget.
     */
    PeoplePage(
        IRepository &repository,
        bool students,
        QWidget *parent = nullptr
    );

    /**
     * @brief Updates the table with current data.
     */
    void refresh();
};

#endif