
cmake_minimum_required(VERSION 3.16)

project(MemoryLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_executable(memory_lab
    src/main.cpp
    src/memory_allocator.cpp
)

target_include_directories(memory_lab PRIVATE include)

# Unit tests
add_executable(allocator_tests
    tests/allocator_tests.cpp
    src/memory_allocator.cpp
)

target_include_directories(allocator_tests PRIVATE include)

add_test(
    NAME MemoryAllocatorTests
    COMMAND allocator_tests
)
add_executable(memory_benchmark
    src/benchmark.cpp
    src/memory_allocator.cpp
)

target_include_directories(memory_benchmark PRIVATE include)