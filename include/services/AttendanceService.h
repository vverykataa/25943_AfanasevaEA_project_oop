#ifndef ATTENDANCE_SERVICE_H
#define ATTENDANCE_SERVICE_H
#include "repositories/IRepository.h"

class AttendanceService
{
private:
    IRepository &repository;

public:
    explicit AttendanceService(IRepository &repository);

    void addStudent(const Student &student);
    void addTeacher(const Teacher &teacher);
    void addGroup(const Group &group);
    void addSubject(const Subject &subject);
    void addLesson(const Lesson &lesson);

    void updateStudent(const Student &student);
    void updateTeacher(const Teacher &teacher);

    void removeStudent(int id);
    void removeTeacher(int id);

    void markAttendance(
        int studentId,
        int lessonId,
        AttendanceStatus status
    );

    std::vector<Student> getStudentsByGroup(int groupId) const;

    std::vector<AttendanceRecord>
    getLessonAttendance(int lessonId) const;

    std::vector<AttendanceRecord>
    getStudentAttendance(int studentId) const;
};

#endif