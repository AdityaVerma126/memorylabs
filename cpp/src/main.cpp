
#include <iostream>
#include "memory_allocator.hpp"

void testFirstFit() {

    std::cout << "\n========== FIRST FIT ==========\n";

    MemoryArena arena(1024);

    void* A = arena.allocate(100);
    void* B = arena.allocate(200);
    void* C = arena.allocate(300);
    void* D = arena.allocate(150);

    arena.deallocate(A);
    arena.deallocate(C);

    std::cout << "\nBefore requesting 250 bytes:\n";
    arena.displayMemory();

    void* result = arena.allocate(250);

    std::cout << "\n250-byte allocation: "
              << (result ? "SUCCESS" : "FAILED") << '\n';

    arena.displayMemory();
}


void testBestFit() {

    std::cout << "\n========== BEST FIT ==========\n";

    MemoryArena arena(1024);

    void* A = arena.allocate(100);
    void* B = arena.allocate(200);
    void* C = arena.allocate(300);
    void* D = arena.allocate(150);

    arena.deallocate(A);
    arena.deallocate(C);

    std::cout << "\nBefore requesting 250 bytes:\n";
    arena.displayMemory();

    void* result = arena.allocateBestFit(250);

    std::cout << "\n250-byte allocation: "
              << (result ? "SUCCESS" : "FAILED") << '\n';

    arena.displayMemory();
}


void testWorstFit() {

    std::cout << "\n========== WORST FIT ==========\n";

    MemoryArena arena(1024);

    void* A = arena.allocate(100);
    void* B = arena.allocate(200);
    void* C = arena.allocate(300);
    void* D = arena.allocate(150);

    arena.deallocate(A);
    arena.deallocate(C);

    std::cout << "\nBefore requesting 250 bytes:\n";
    arena.displayMemory();

    void* result = arena.allocateWorstFit(250);

    std::cout << "\n250-byte allocation: "
              << (result ? "SUCCESS" : "FAILED") << '\n';

    arena.displayMemory();
}


int main() {

    std::cout << "Welcome to MemoryLab!\n";
    std::cout << "Allocation Strategy Comparison\n";

    testFirstFit();
    testBestFit();
    testWorstFit();

    return 0;
}
