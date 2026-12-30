
#include <iostream>
#include "memory_allocator.hpp"

int main() {

    std::cout << "Welcome to MemoryLab!\n";
    std::cout << "----------------------\n";

    MemoryArena arena(1024);

    void* A = arena.allocate(200);
    void* B = arena.allocate(300);
    void* C = arena.allocate(100);

    std::cout << "\nInitial Allocations:\n";

    std::cout << "A: " << (A ? "SUCCESS" : "FAILED") << '\n';
    std::cout << "B: " << (B ? "SUCCESS" : "FAILED") << '\n';
    std::cout << "C: " << (C ? "SUCCESS" : "FAILED") << '\n';

    arena.displayMemory();

    // Deallocate B.
    std::cout << "\nDeallocating B...\n";

    if (arena.deallocate(B)) {
        std::cout << "B released successfully!\n";
    }

    arena.displayMemory();

    // Deallocate C.
    std::cout << "\nDeallocating C...\n";

    if (arena.deallocate(C)) {
        std::cout << "C released successfully!\n";
    }

    arena.displayMemory();

    return 0;
}
