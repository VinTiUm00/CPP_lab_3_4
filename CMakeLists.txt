cmake_minimum_required(VERSION 3.10.0)
project(lab_4 VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab4
    src/main.cpp
    src/simple_container.cpp
)

target_include_directories(lab4 PRIVATE include)
