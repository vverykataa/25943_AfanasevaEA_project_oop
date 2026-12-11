#ifndef TEACHER_H
#define TEACHER_H
#include "models/Person.h"

/**
 * @brief Stores information about a teacher.
 *
 * Inherits from Person.
 */
class Teacher : public Person
{
private:
    std::string department; ///< Teacher department.

public:
    /**
     * @brief Creates a teacher.
     * @param id Teacher ID.
     * @param name Teacher name.
     * @param department Teacher department.
     * @throws std::invalid_argument If the data is invalid.
     */
    Teacher(int id, const std::string &name,
            const std::string &department);

    /**
     * @brief Returns the teacher department.
     * @return Department name.
     */
    const std::string &getDepartment() const;

    /**
     * @brief Changes the teacher department.
     * @param department New department name.
     * @throws std::invalid_argument If the department is empty.
     */
    void setDepartment(const std::string &department);

    /**
     * @brief Returns the teacher role.
     * @return The string "Teacher".
     */
    std::string getRole() const override;

    /**
     * @brief Teacher destructor.
     */
    ~Teacher() override = default;
};

#endif