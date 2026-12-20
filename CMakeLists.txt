cmake_minimum_required(VERSION 3.20)
project(elgo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(elgo
    src/main.cpp
    src/memory/MemMan.cpp
)
target_include_directories(elgo PRIVATE src)
