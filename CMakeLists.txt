cmake_minimum_required(VERSION 3.20)
project(donem_projesi CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cekirdek
    src/Student.cpp
    src/Storage.cpp
    src/SurnameKey.cpp
    src/GradeBook.cpp
    src/Reports.cpp
    src/CourseSummary.cpp
    src/Grades.cpp
    src/ReportCard.cpp
    src/Course.cpp
    src/Enrollment.cpp
    src/Assessment.cpp
    src/Exam.cpp
    src/Homework.cpp
    src/Project.cpp
    src/GradeBookError.cpp
    src/InvalidGrade.cpp
    src/WeightError.cpp
    src/MissingStudent.cpp
)
target_include_directories(cekirdek PUBLIC include)
if(MSVC)
    target_compile_options(cekirdek PUBLIC /W4 /utf-8)
else()
    target_compile_options(cekirdek PUBLIC -Wall -Wextra -Wpedantic)
endif()

add_executable(uygulama src/main.cpp)
target_link_libraries(uygulama PRIVATE cekirdek)

enable_testing()
add_executable(testler tests/testler.cpp tests/Probe.cpp)
target_link_libraries(testler PRIVATE cekirdek)
add_test(NAME tum_testler COMMAND testler)
add_test(NAME menu COMMAND ${CMAKE_COMMAND} -DAPP=$<TARGET_FILE:uygulama>
         -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/menu.cmake)
