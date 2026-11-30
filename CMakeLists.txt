cmake_minimum_required(VERSION 3.21)

project(AttendanceSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

qt_standard_project_setup()

qt_add_executable(attendance_system
    src/main.cpp
)

target_link_libraries(attendance_system PRIVATE
    Qt6::Widgets
    Qt6::Sql
)