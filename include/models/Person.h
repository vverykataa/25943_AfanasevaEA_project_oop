#ifndef PERSON_H
#define PERSON_H
#include <string>

class Person
{
private:
    int id;
    std::string name;

public:
    Person(int id, const std::string &name);

    int getId() const;
    const std::string &getName() const;

    void setName(const std::string &name);

    virtual std::string getRole() const = 0;

    virtual ~Person() = default;
};

#endif