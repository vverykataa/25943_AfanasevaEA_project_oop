#ifndef IREPOSITORY_H
#define IREPOSITORY_H
#include <vector>
#include "models/Student.h"
#include "models/Teacher.h"
#include "models/Group.h"
#include "models/Subject.h"
#include "models/Lesson.h"
#include "models/AttendanceRecord.h"

class IRepository
{
public:
    virtual void addStudent(const Student &student) = 0;
    virtual void addTeacher(const Teacher &teacher) = 0;
    virtual void addGroup(const Group &group) = 0;
    virtual void addSubject(const Subject &subject) = 0;
    virtual void addLesson(const Lesson &lesson) = 0;

    virtual void updateStudent(const Student &student) = 0;
    virtual void updateTeacher(const Teacher &teacher) = 0;

    virtual void removeStudent(int id) = 0;
    virtual void removeTeacher(int id) = 0;

    virtual void saveAttendance(
        const AttendanceRecord &record) = 0;

    virtual std::vector<Student> getStudents() const = 0;
    virtual std::vector<Teacher> getTeachers() const = 0;
    virtual std::vector<Group> getGroups() const = 0;
    virtual std::vector<Subject> getSubjects() const = 0;
    virtual std::vector<Lesson> getLessons() const = 0;

    virtual std::vector<AttendanceRecord>
    getAttendance() const = 0;

    virtual ~IRepository() = default;
};

#endif