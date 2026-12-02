#include "services/AttendanceService.h"
#include <algorithm>
#include <stdexcept>

namespace
{
    template <typename T>
    T findItem(const std::vector<T> &items,
               int id,
               const char *message)
    {
        for (const T &item : items)
        {
            if (item.getId() == id)
            {
                return item;
            }
        }

        throw std::invalid_argument(message);
    }
}

AttendanceService::AttendanceService(IRepository &repository)
    : repository(repository)
{
}

void AttendanceService::addStudent(const Student &student)
{
    findItem(
        repository.getGroups(),
        student.getGroupId(),
        "Group not found"
    );

    repository.addStudent(student);
}

void AttendanceService::addTeacher(const Teacher &teacher)
{
    repository.addTeacher(teacher);
}

void AttendanceService::addGroup(const Group &group)
{
    repository.addGroup(group);
}

void AttendanceService::addSubject(const Subject &subject)
{
    repository.addSubject(subject);
}

void AttendanceService::addLesson(const Lesson &lesson)
{
    findItem(
        repository.getGroups(),
        lesson.getGroupId(),
        "Group not found"
    );

    findItem(
        repository.getSubjects(),
        lesson.getSubjectId(),
        "Subject not found"
    );

    findItem(
        repository.getTeachers(),
        lesson.getTeacherId(),
        "Teacher not found"
    );

    repository.addLesson(lesson);
}

void AttendanceService::updateStudent(const Student &student)
{
    Student oldStudent = findItem(
        repository.getStudents(),
        student.getId(),
        "Student not found"
    );

    findItem(
        repository.getGroups(),
        student.getGroupId(),
        "Group not found"
    );

    if (oldStudent.getGroupId() != student.getGroupId())
    {
        for (const AttendanceRecord &record :
             repository.getAttendance())
        {
            if (record.getStudentId() == student.getId())
            {
                throw std::invalid_argument(
                    "Student has attendance records"
                );
            }
        }
    }

    repository.updateStudent(student);
}

void AttendanceService::updateTeacher(const Teacher &teacher)
{
    repository.updateTeacher(teacher);
}

void AttendanceService::removeStudent(int id)
{
    for (const AttendanceRecord &record :
         repository.getAttendance())
    {
        if (record.getStudentId() == id)
        {
            throw std::invalid_argument(
                "Student has attendance records"
            );
        }
    }

    repository.removeStudent(id);
}

void AttendanceService::removeTeacher(int id)
{
    for (const Lesson &lesson : repository.getLessons())
    {
        if (lesson.getTeacherId() == id)
        {
            throw std::invalid_argument(
                "Teacher has lessons"
            );
        }
    }

    repository.removeTeacher(id);
}

void AttendanceService::markAttendance(
    int studentId,
    int lessonId,
    AttendanceStatus status)
{
    Student student = findItem(
        repository.getStudents(),
        studentId,
        "Student not found"
    );

    Lesson lesson = findItem(
        repository.getLessons(),
        lessonId,
        "Lesson not found"
    );

    if (student.getGroupId() != lesson.getGroupId())
    {
        throw std::invalid_argument(
            "Student is in another group"
        );
    }

    AttendanceRecord record(studentId, lessonId, status);

    repository.saveAttendance(record);
}

std::vector<Student>
AttendanceService::getStudentsByGroup(int groupId) const
{
    findItem(
        repository.getGroups(),
        groupId,
        "Group not found"
    );

    std::vector<Student> result;

    for (const Student &student : repository.getStudents())
    {
        if (student.getGroupId() == groupId)
        {
            result.push_back(student);
        }
    }

    return result;
}

std::vector<AttendanceRecord>
AttendanceService::getLessonAttendance(int lessonId) const
{
    Lesson lesson = findItem(
        repository.getLessons(),
        lessonId,
        "Lesson not found"
    );

    auto students = getStudentsByGroup(lesson.getGroupId());
    auto records = repository.getAttendance();

    std::vector<AttendanceRecord> result;

    for (const Student &student : students)
    {
        auto it = std::find_if(
            records.begin(),
            records.end(),
            [&student, lessonId](const AttendanceRecord &record)
            {
                return record.getStudentId() == student.getId() &&
                       record.getLessonId() == lessonId;
            }
        );

        if (it != records.end())
        {
            result.push_back(*it);
        }
        else
        {
            result.emplace_back(
                student.getId(),
                lessonId,
                AttendanceStatus::NotMarked
            );
        }
    }

    return result;
}

std::vector<AttendanceRecord>
AttendanceService::getStudentAttendance(int studentId) const
{
    findItem(
        repository.getStudents(),
        studentId,
        "Student not found"
    );

    std::vector<AttendanceRecord> result;

    for (const AttendanceRecord &record :
         repository.getAttendance())
    {
        if (record.getStudentId() == studentId)
        {
            result.push_back(record);
        }
    }

    return result;
}