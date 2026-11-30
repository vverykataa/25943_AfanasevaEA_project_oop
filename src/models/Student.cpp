#include "models/Student.h"
#include <stdexcept>

Student::Student(int id, const std::string &name, int groupId)
    : Person(id, name), groupId(0)
{
    setGroupId(groupId);
}

int Student::getGroupId() const
{
    return groupId;
}

void Student::setGroupId(int groupId)
{
    if (groupId <= 0)
    {
        throw std::invalid_argument("Invalid group ID");
    }

    this->groupId = groupId;
}

std::string Student::getRole() const
{
    return "Student";
}