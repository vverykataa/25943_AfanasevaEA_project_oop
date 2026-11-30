#include "models/Person.h"
#include <stdexcept>

Person::Person(int id, const std::string &name)
    : id(id)
{
    if (id <= 0)
    {
        throw std::invalid_argument("Invalid ID");
    }

    setName(name);
}

int Person::getId() const
{
    return id;
}

const std::string &Person::getName() const
{
    return name;
}

void Person::setName(const std::string &name)
{
    if (name.find_first_not_of(" \t\n\r") == std::string::npos)
    {
        throw std::invalid_argument("Name is empty");
    }

    this->name = name;
}