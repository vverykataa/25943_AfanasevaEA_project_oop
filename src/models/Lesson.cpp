#include "models/Lesson.h"
#include <stdexcept>

namespace
{
    bool isNumber(const std::string &text)
    {
        return !text.empty() &&
               text.find_first_not_of("0123456789") ==
               std::string::npos;
    }

    bool isValidDate(const std::string &date)
    {
        if (date.size() != 10 ||
            date[4] != '-' ||
            date[7] != '-')
        {
            return false;
        }

        if (!isNumber(date.substr(0, 4)) ||
            !isNumber(date.substr(5, 2)) ||
            !isNumber(date.substr(8, 2)))
        {
            return false;
        }

        int year = std::stoi(date.substr(0, 4));
        int month = std::stoi(date.substr(5, 2));
        int day = std::stoi(date.substr(8, 2));

        if (year < 1 || month < 1 || month > 12)
        {
            return false;
        }

        int days[] = {
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31
        };

        bool leapYear =
            year % 400 == 0 ||
            (year % 4 == 0 && year % 100 != 0);

        if (leapYear)
        {
            days[1] = 29;
        }

        return day >= 1 && day <= days[month - 1];
    }

    bool isValidTime(const std::string &time)
    {
        if (time.size() != 5 || time[2] != ':')
        {
            return false;
        }

        if (!isNumber(time.substr(0, 2)) ||
            !isNumber(time.substr(3, 2)))
        {
            return false;
        }

        int hour = std::stoi(time.substr(0, 2));
        int minute = std::stoi(time.substr(3, 2));

        return hour >= 0 && hour <= 23 &&
               minute >= 0 && minute <= 59;
    }
}

Lesson::Lesson(int id,
               const std::string &date,
               const std::string &time,
               int groupId,
               int subjectId,
               int teacherId)
    : id(id),
      date(date),
      time(time),
      groupId(groupId),
      subjectId(subjectId),
      teacherId(teacherId)
{
    if (id <= 0 ||
        groupId <= 0 ||
        subjectId <= 0 ||
        teacherId <= 0)
    {
        throw std::invalid_argument("Invalid ID");
    }

    if (!isValidDate(date))
    {
        throw std::invalid_argument("Invalid date");
    }

    if (!isValidTime(time))
    {
        throw std::invalid_argument("Invalid time");
    }
}

int Lesson::getId() const
{
    return id;
}

const std::string &Lesson::getDate() const
{
    return date;
}

const std::string &Lesson::getTime() const
{
    return time;
}

int Lesson::getGroupId() const
{
    return groupId;
}

int Lesson::getSubjectId() const
{
    return subjectId;
}

int Lesson::getTeacherId() const
{
    return teacherId;
}