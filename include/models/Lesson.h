#ifndef LESSON_H
#define LESSON_H
#include <string>

class Lesson
{
private:
    int id;
    std::string date;
    std::string time;

    int groupId;
    int subjectId;
    int teacherId;

public:
    Lesson(int id,
           const std::string &date,
           const std::string &time,
           int groupId,
           int subjectId,
           int teacherId);

    int getId() const;

    const std::string &getDate() const;
    const std::string &getTime() const;

    int getGroupId() const;
    int getSubjectId() const;
    int getTeacherId() const;
};

#endif