#ifndef LESSON_H
#define LESSON_H
#include <string>

/**
 * @brief Stores information about a lesson.
 *
 * Connects a group, a subject and a teacher.
 */
class Lesson
{
private:
    int id;           ///< Lesson ID.
    std::string date; ///< Lesson date.
    std::string time; ///< Lesson start time.

    int groupId;      ///< Group ID.
    int subjectId;    ///< Subject ID.
    int teacherId;    ///< Teacher ID.

public:
    /**
     * @brief Creates a lesson.
     * @param id Lesson ID.
     * @param date Date in YYYY-MM-DD format.
     * @param time Time in HH:MM format.
     * @param groupId Group ID.
     * @param subjectId Subject ID.
     * @param teacherId Teacher ID.
     * @throws std::invalid_argument If the data is invalid.
     */
    Lesson(int id,
           const std::string &date,
           const std::string &time,
           int groupId,
           int subjectId,
           int teacherId);

    /**
     * @brief Returns the lesson ID.
     * @return Lesson ID.
     */
    int getId() const;

    /**
     * @brief Returns the lesson date.
     * @return Lesson date.
     */
    const std::string &getDate() const;

    /**
     * @brief Returns the lesson start time.
     * @return Lesson start time.
     */
    const std::string &getTime() const;

    /**
     * @brief Returns the group ID.
     * @return Group ID.
     */
    int getGroupId() const;

    /**
     * @brief Returns the subject ID.
     * @return Subject ID.
     */
    int getSubjectId() const;

    /**
     * @brief Returns the teacher ID.
     * @return Teacher ID.
     */
    int getTeacherId() const;
};

#endif