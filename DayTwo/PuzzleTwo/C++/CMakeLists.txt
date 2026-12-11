cmake_minimum_required(VERSION 3.30)

set(CMAKE_CXX_EXTENSIONS off)
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED on)

set(CMAKE_CXX_FLAGS_DEBUG "-g -ggdb")

project(
    PuzzleTwo
    VERSION 0.1.0
    LANGUAGES CXX
)

add_executable(
    ${CMAKE_PROJECT_NAME}
    main.cpp
)
