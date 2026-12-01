#include "models/Group.h"
#include <stdexcept>

Group::Group(int id, const std::string &name)
    : id(id)
{
    if (id <= 0)
    {
        throw std::invalid_argument("Invalid group ID");
    }

    setName(name);
}

int Group::getId() const
{
    return id;
}

const std::string &Group::getName() const
{
    return name;
}

void Group::setName(const std::string &name)
{
    if (name.find_first_not_of(" \t\n\r") == std::string::npos)
    {
        throw std::invalid_argument("Group name is empty");
    }

    this->name = name;
}