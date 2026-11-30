#ifndef TEACHER_H
#define TEACHER_H
#include "models/Person.h"

class Teacher : public Person
{
private:
    std::string department;

public:
    Teacher(int id, const std::string &name,
            const std::string &department);

    const std::string &getDepartment() const;

    void setDepartment(const std::string &department);

    std::string getRole() const override;

    ~Teacher() override = default;
};

#endif