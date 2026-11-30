#ifndef STUDENT_H
#define STUDENT_H
#include "models/Person.h"

class Student : public Person
{
private:
    int groupId;

public:
    Student(int id, const std::string &name, int groupId);

    int getGroupId() const;

    void setGroupId(int groupId);

    std::string getRole() const override;

    ~Student() override = default;
};

#endif