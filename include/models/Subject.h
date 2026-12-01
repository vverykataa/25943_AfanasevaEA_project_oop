#ifndef SUBJECT_H
#define SUBJECT_H
#include <string>

class Subject
{
private:
    int id;
    std::string name;

public:
    Subject(int id, const std::string &name);

    int getId() const;
    const std::string &getName() const;

    void setName(const std::string &name);
};

#endif