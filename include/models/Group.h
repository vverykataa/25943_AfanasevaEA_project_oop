#ifndef GROUP_H
#define GROUP_H
#include <string>

class Group
{
private:
    int id;
    std::string name;

public:
    Group(int id, const std::string &name);

    int getId() const;
    const std::string &getName() const;

    void setName(const std::string &name);
};

#endif