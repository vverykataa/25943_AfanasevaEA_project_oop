#include "repositories/InMemoryRepository.h"
#include <algorithm>
#include <stdexcept>

namespace
{
    template <typename T>
    auto findItem(std::vector<T> &items, int id)
    {
        return std::find_if(
            items.begin(),
            items.end(),
            [id](const T &item)
            {
                return item.getId() == id;
            });
    }

    template <typename T>
    void addItem(std::vector<T> &items, const T &item)
    {
        if (findItem(items, item.getId()) != items.end())
        {
            throw std::invalid_argument("ID already exists");
        }

        items.push_back(item);
    }

    template <typename T>
    void updateItem(std::vector<T> &items, const T &item)
    {
        auto it = findItem(items, item.getId());

        if (it == items.end())
        {
            throw std::invalid_argument("Item not found");
        }

        *it = item;
    }

    template <typename T>
    void removeItem(std::vector<T> &items, int id)
    {
        auto it = findItem(items, id);

        if (it == items.end())
        {
            throw std::invalid_argument("Item not found");
        }

        items.erase(it);
    }
}

void InMemoryRepository::addStudent(const Student &student)
{
    addItem(students, student);
}

void InMemoryRepository::addTeacher(const Teacher &teacher)
{
    addItem(teachers, teacher);
}

void InMemoryRepository::addGroup(const Group &group)
{
    addItem(groups, group);
}

void InMemoryRepository::addSubject(const Subject &subject)
{
    addItem(subjects, subject);
}

void InMemoryRepository::addLesson(const Lesson &lesson)
{
    addItem(lessons, lesson);
}

void InMemoryRepository::updateStudent(const Student &student)
{
    updateItem(students, student);
}

void InMemoryRepository::updateTeacher(const Teacher &teacher)
{
    updateItem(teachers, teacher);
}

void InMemoryRepository::removeStudent(int id)
{
    removeItem(students, id);
}

void InMemoryRepository::removeTeacher(int id)
{
    removeItem(teachers, id);
}

void InMemoryRepository::saveAttendance(
    const AttendanceRecord &record)
{
    for (AttendanceRecord &item : attendance)
    {
        if (item.getStudentId() == record.getStudentId() &&
            item.getLessonId() == record.getLessonId())
        {
            item.setStatus(record.getStatus());
            return;
        }
    }

    attendance.push_back(record);
}

std::vector<Student> InMemoryRepository::getStudents() const
{
    return students;
}

std::vector<Teacher> InMemoryRepository::getTeachers() const
{
    return teachers;
}

std::vector<Group> InMemoryRepository::getGroups() const
{
    return groups;
}

std::vector<Subject> InMemoryRepository::getSubjects() const
{
    return subjects;
}

std::vector<Lesson> InMemoryRepository::getLessons() const
{
    return lessons;
}

std::vector<AttendanceRecord>
InMemoryRepository::getAttendance() const
{
    return attendance;
}