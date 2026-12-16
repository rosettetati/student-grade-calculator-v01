cmake_minimum_required(VERSION 3.16)

project(StudentGradeCalculator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(student_calc
    main.cpp
    Person.cpp
)

if(MSVC)
    target_compile_options(student_calc PRIVATE /W4)
else()
    target_compile_options(student_calc PRIVATE -Wall -Wextra)
endif()
