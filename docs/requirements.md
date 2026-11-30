# System Requirements

## 1. Project Name

Student Attendance System

## 2. Project Goal

The goal of this project is to create a program for student attendance. The program helps teachers save attendance data, view student records and create reports.

## 3. Main Functions

The program can:

- Add, edit and remove students.
- Add, edit and remove teachers.
- Create student groups.
- Add subjects.
- Create lessons.
- Mark student attendance.
- View attendance history.
- Calculate attendance rates.
- Save and load data.
- Export reports to CSV files.

## 4. Attendance Status

A student can have one of these statuses:

- Present
- Absent
- Late
- Excused
- Not marked

Each student can have only one attendance status for each lesson.

## 5. Attendance Rate

The program counts present and late students as attending.

Excused and not marked records are not used in the attendance rate.

If there are no records for the calculation, the program shows "No data".

## 6. Tools

- C++17
- Qt 6
- SQLite
- CMake
- Google Test
- Git and GitHub

## 7. Other Requirements

- The program must have a graphical interface.
- The program must check input data.
- The program must save data after closing.
- The program must show error messages.
- The main classes must have tests.
- The project must have documentation.
- The project must have a test coverage report.