#include "models/Subject.h"
#include <stdexcept>

Subject::Subject(int id, const std::string &name)
    : id(id)
{
    if (id <= 0)
    {
        throw std::invalid_argument("Invalid subject ID");
    }

    setName(name);
}

int Subject::getId() const
{
    return id;
}

const std::string &Subject::getName() const
{
    return name;
}

void Subject::setName(const std::string &name)
{
    if (name.find_first_not_of(" \t\n\r") == std::string::npos)
    {
        throw std::invalid_argument("Subject name is empty");
    }

    this->name = name;
}