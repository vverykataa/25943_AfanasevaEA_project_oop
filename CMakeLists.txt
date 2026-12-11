cmake_minimum_required(VERSION 3.24)

project(AttendanceSystem VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(attendance_core STATIC
    include/models/Person.h
    include/models/Student.h
    include/models/Teacher.h
    include/models/Group.h
    include/models/Subject.h

    src/models/Person.cpp
    src/models/Student.cpp
    src/models/Teacher.cpp
    src/models/Group.cpp
    src/models/Subject.cpp

    include/models/Lesson.h
    include/models/AttendanceRecord.h
    include/models/AttendanceStatus.h

    src/models/Lesson.cpp
    src/models/AttendanceRecord.cpp

    include/repositories/IRepository.h
    include/repositories/InMemoryRepository.h
    
    src/repositories/InMemoryRepository.cpp

    include/services/AttendanceService.h
    src/services/AttendanceService.cpp

    include/repositories/SQLiteRepository.h
    src/repositories/SQLiteRepository.cpp

    include/models/AttendanceStats.h
    src/models/AttendanceStats.cpp

    include/services/StatisticsService.h
    src/services/StatisticsService.cpp

    include/services/ReportGenerator.h
    include/services/CsvReportGenerator.h

    src/services/ReportGenerator.cpp
    src/services/CsvReportGenerator.cpp

    include/services/HtmlReportGenerator.h
    src/services/HtmlReportGenerator.cpp

)

target_include_directories(attendance_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

target_link_libraries(attendance_core PUBLIC
    Qt6::Sql
)

qt_standard_project_setup()

qt_add_executable(attendance_system
    src/main.cpp

    gui/MainWindow.h
    gui/MainWindow.cpp

    gui/PeoplePage.h
    gui/PeoplePage.cpp

    gui/LessonsPage.h
    gui/LessonsPage.cpp

    gui/AttendancePage.h
    gui/AttendancePage.cpp

    gui/StatisticsPage.h
    gui/StatisticsPage.cpp

    gui/ReportsPage.h
    gui/ReportsPage.cpp
)

target_include_directories(attendance_system PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/gui
)

target_link_libraries(attendance_system PRIVATE
    attendance_core
    Qt6::Widgets
    Qt6::Sql
)

include(CTest)

if(BUILD_TESTING)
    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(googletest)

    add_executable(attendance_tests
        tests/test_person.cpp
        tests/test_student.cpp
        tests/test_teacher.cpp
        tests/test_group.cpp
        tests/test_subject.cpp
        tests/test_lesson.cpp
        tests/test_attendance_record.cpp
        tests/test_repository.cpp
        tests/test_attendance_service.cpp
        tests/main.cpp
        tests/test_sqlite_repository.cpp
        tests/test_statistics.cpp
        tests/test_report.cpp
        tests/test_html_report.cpp
    )

    target_link_libraries(attendance_tests PRIVATE
    attendance_core
    GTest::gtest
)

    include(GoogleTest)
    gtest_discover_tests(attendance_tests)
endif()

option(ENABLE_COVERAGE "Enable code coverage" OFF)

if(ENABLE_COVERAGE)
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        message(FATAL_ERROR "Coverage requires Clang")
    endif()

    target_compile_options(attendance_core PRIVATE
        -fprofile-instr-generate
        -fcoverage-mapping
    )

    target_link_options(attendance_core INTERFACE
        -fprofile-instr-generate
    )
endif()