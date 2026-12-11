#ifndef SUBJECT_H
#define SUBJECT_H
#include <string>

/**
 * @brief Stores information about a subject.
 */
class Subject
{
private:
    int id;           ///< Subject ID.
    std::string name; ///< Subject name.

public:
    /**
     * @brief Creates a subject.
     * @param id Subject ID.
     * @param name Subject name.
     * @throws std::invalid_argument If the data is invalid.
     */
    Subject(int id, const std::string &name);

    /**
     * @brief Returns the subject ID.
     * @return Subject ID.
     */
    int getId() const;

    /**
     * @brief Returns the subject name.
     * @return Subject name.
     */
    const std::string &getName() const;

    /**
     * @brief Changes the subject name.
     * @param name New subject name.
     * @throws std::invalid_argument If the name is empty.
     */
    void setName(const std::string &name);
};

#endif