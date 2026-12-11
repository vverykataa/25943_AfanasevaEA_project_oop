#ifndef STUDENT_H
#define STUDENT_H
#include "models/Person.h"

/**
 * @brief Stores information about a student.
 *
 * Inherits from Person.
 */
class Student : public Person
{
private:
    int groupId; ///< Student group ID.

public:
    /**
     * @brief Creates a student.
     * @param id Student ID.
     * @param name Student name.
     * @param groupId Group ID.
     * @throws std::invalid_argument If the data is invalid.
     */
    Student(int id, const std::string &name, int groupId);

    /**
     * @brief Returns the group ID.
     * @return Group ID.
     */
    int getGroupId() const;

    /**
     * @brief Changes the student group.
     * @param groupId New group ID.
     * @throws std::invalid_argument If the group ID is invalid.
     */
    void setGroupId(int groupId);

    /**
     * @brief Returns the student role.
     * @return The string "Student".
     */
    std::string getRole() const override;

    /**
     * @brief Student destructor.
     */
    ~Student() override = default;
};

#endif