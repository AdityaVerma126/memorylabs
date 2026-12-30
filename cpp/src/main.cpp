
#include <iostream>
#include "memory_allocator.hpp"

int main() {

    std::cout << "Welcome to MemoryLab!\n";
    std::cout << "----------------------\n";

    MemoryArena arena(1024);

    std::cout << "Memory Arena Created: "
              << arena.getCapacity() << " bytes\n\n";

    void* allocationA = arena.allocate(200);
    void* allocationB = arena.allocate(300);
    void* allocationC = arena.allocate(100);

    std::cout << "Allocation Results:\n";

    std::cout << "A (200 bytes): "
              << (allocationA ? "SUCCESS" : "FAILED") << '\n';

    std::cout << "B (300 bytes): "
              << (allocationB ? "SUCCESS" : "FAILED") << '\n';

    std::cout << "C (100 bytes): "
              << (allocationC ? "SUCCESS" : "FAILED") << '\n';
              
    void* allocationD = arena.allocate(500);

    std::cout << "D (500 bytes): "
          << (allocationD ? "SUCCESS" : "FAILED") << '\n';

    std::cout << "\nAllocated Addresses:\n";

    std::cout << "A: " << allocationA << '\n';
    std::cout << "B: " << allocationB << '\n';
    std::cout << "C: " << allocationC << '\n';
    std::cout << "D: " << allocationD << '\n';

    return 0;
}
