#ifndef GROUP_H
#define GROUP_H
#include <string>

/**
 * @brief Stores information about a student group.
 */
class Group
{
private:
    int id;           ///< Group ID.
    std::string name; ///< Group name.

public:
    /**
     * @brief Creates a group.
     * @param id Group ID.
     * @param name Group name.
     * @throws std::invalid_argument If the data is invalid.
     */
    Group(int id, const std::string &name);

    /**
     * @brief Returns the group ID.
     * @return Group ID.
     */
    int getId() const;

    /**
     * @brief Returns the group name.
     * @return Group name.
     */
    const std::string &getName() const;

    /**
     * @brief Changes the group name.
     * @param name New group name.
     * @throws std::invalid_argument If the name is empty.
     */
    void setName(const std::string &name);
};

#endif