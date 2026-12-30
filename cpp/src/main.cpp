
#include <iostream>
#include "memory_allocator.hpp"

int main() {

    std::cout << "Welcome to MemoryLab!\n";
    std::cout << "----------------------\n";

    MemoryArena arena(1024);

    std::cout << "Memory Arena Created Successfully!\n";

    std::cout << "Total Capacity: "
              << arena.getCapacity()
              << " bytes\n";

    std::cout << "Starting Address: "
              << static_cast<void*>(arena.getMemory())
              << "\n";

    return 0;
}
