
cmake_minimum_required(VERSION 3.16)

project(MemoryLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(memory_lab
    src/main.cpp
    src/memory_allocator.cpp
)

target_include_directories(memory_lab PRIVATE include)
