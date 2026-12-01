#ifndef IN_MEMORY_REPOSITORY_H
#define IN_MEMORY_REPOSITORY_H
#include "repositories/IRepository.h"

class InMemoryRepository : public IRepository
{
private:
    std::vector<Student> students;
    std::vector<Teacher> teachers;
    std::vector<Group> groups;
    std::vector<Subject> subjects;
    std::vector<Lesson> lessons;
    std::vector<AttendanceRecord> attendance;

public:
    void addStudent(const Student &student) override;
    void addTeacher(const Teacher &teacher) override;
    void addGroup(const Group &group) override;
    void addSubject(const Subject &subject) override;
    void addLesson(const Lesson &lesson) override;

    void updateStudent(const Student &student) override;
    void updateTeacher(const Teacher &teacher) override;

    void removeStudent(int id) override;
    void removeTeacher(int id) override;

    void saveAttendance(
        const AttendanceRecord &record) override;

    std::vector<Student> getStudents() const override;
    std::vector<Teacher> getTeachers() const override;
    std::vector<Group> getGroups() const override;
    std::vector<Subject> getSubjects() const override;
    std::vector<Lesson> getLessons() const override;

    std::vector<AttendanceRecord>
    getAttendance() const override;

    ~InMemoryRepository() override = default;
};

#endif