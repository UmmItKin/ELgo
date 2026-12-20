cmake_minimum_required(VERSION 3.20)
project(elgo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(elgo
    src/main.cpp
)
if(WIN32)
    target_sources(elgo PRIVATE src/memory/MemMan.cpp src/platform/Windows.cpp)
else()
    target_sources(elgo PRIVATE src/memory/MemManLinux.cpp src/platform/Linux.cpp)
endif()
target_include_directories(elgo PRIVATE src)
