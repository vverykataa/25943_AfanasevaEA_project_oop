#ifndef PERSON_H
#define PERSON_H
#include <string>

/**
 * @brief Abstract base class for students and teachers.
 */
class Person
{
private:
    int id;           ///< Person ID.
    std::string name; ///< Person name.

public:
    /**
     * @brief Creates a person.
     * @param id Person ID.
     * @param name Person name.
     * @throws std::invalid_argument If the ID or name is invalid.
     */
    Person(int id, const std::string &name);

    /**
     * @brief Returns the person ID.
     * @return Person ID.
     */
    int getId() const;

    /**
     * @brief Returns the person name.
     * @return Person name.
     */
    const std::string &getName() const;

    /**
     * @brief Changes the person name.
     * @param name New name.
     * @throws std::invalid_argument If the name is empty.
     */
    void setName(const std::string &name);

    /**
     * @brief Returns the role of the person.
     * @return Person role.
     */
    virtual std::string getRole() const = 0;

    /**
     * @brief Virtual destructor.
     */
    virtual ~Person() = default;
};

#endif