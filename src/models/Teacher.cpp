#include "models/Teacher.h"
#include <stdexcept>

Teacher::Teacher(int id, const std::string &name,
                 const std::string &department)
    : Person(id, name)
{
    setDepartment(department);
}

const std::string &Teacher::getDepartment() const
{
    return department;
}

void Teacher::setDepartment(const std::string &department)
{
    if (department.find_first_not_of(" \t\n\r") == std::string::npos)
    {
        throw std::invalid_argument("Department is empty");
    }

    this->department = department;
}

std::string Teacher::getRole() const
{
    return "Teacher";
}