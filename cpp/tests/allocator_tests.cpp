
#include <iostream>
#include <cassert>
#include "memory_allocator.hpp"

void testBasicAllocation()
{

    MemoryArena arena(1024);

    void *A = arena.allocate(200);
    void *B = arena.allocate(300);

    assert(A != nullptr);
    assert(B != nullptr);

    std::cout << "Basic allocation: PASSED\n";
}

void testAllocationFailure()
{

    MemoryArena arena(1024);

    void *A = arena.allocate(1024);
    void *B = arena.allocate(1);

    assert(A != nullptr);
    assert(B == nullptr);

    std::cout << "Allocation failure: PASSED\n";
}

void testDeallocation()
{

    MemoryArena arena(1024);

    void *A = arena.allocate(200);

    assert(A != nullptr);
    assert(arena.deallocate(A));

    std::cout << "Deallocation: PASSED\n";
}

void testDoubleDeallocation()
{

    MemoryArena arena(1024);

    void *A = arena.allocate(200);

    assert(arena.deallocate(A));

    // The same block must not be freed twice.
    assert(!arena.deallocate(A));

    std::cout << "Double deallocation protection: PASSED\n";
}
void testInvalidDeallocation()
{

    MemoryArena arena(1024);

    void *A = arena.allocate(200);

    assert(A != nullptr);

    // Case 1: Null pointer
    assert(!arena.deallocate(nullptr));

    // Case 2: Pointer outside the arena
    int outsideVariable = 10;
    assert(!arena.deallocate(&outsideVariable));

    // Case 3: Pointer inside the arena,
    // but not at the beginning of an allocated block.
    char *invalidPointer = static_cast<char *>(A) + 1;
    assert(!arena.deallocate(invalidPointer));

    // Original allocation must still be valid.
    assert(arena.deallocate(A));

    std::cout << "Invalid pointer protection: PASSED\n";
}

void testCoalescing()
{

    MemoryArena arena(1024);

    void *A = arena.allocate(200);
    void *B = arena.allocate(300);
    void *C = arena.allocate(100);

    assert(A != nullptr);
    assert(B != nullptr);
    assert(C != nullptr);

    assert(arena.deallocate(B));
    assert(arena.deallocate(C));

    // The merged free block should now be 824 bytes.
    void *largeBlock = arena.allocate(824);

    assert(largeBlock != nullptr);

    std::cout << "Block coalescing: PASSED\n";
}

void testBestFit()
{

    MemoryArena arena(1024);

    void *A = arena.allocate(100);
    void *B = arena.allocate(200);
    void *C = arena.allocate(300);
    void *D = arena.allocate(150);

    assert(arena.deallocate(A));
    assert(arena.deallocate(C));

    void *result = arena.allocateBestFit(250);

    assert(result != nullptr);

    std::size_t offset =
        static_cast<char *>(result) - arena.getMemory();

    assert(offset == 750);

    std::cout << "Best Fit: PASSED\n";
}

void testWorstFit()
{

    MemoryArena arena(1024);

    void *A = arena.allocate(100);
    void *B = arena.allocate(200);
    void *C = arena.allocate(300);
    void *D = arena.allocate(150);

    assert(arena.deallocate(A));
    assert(arena.deallocate(C));

    void *result = arena.allocateWorstFit(250);

    assert(result != nullptr);

    std::size_t offset =
        static_cast<char *>(result) - arena.getMemory();

    assert(offset == 300);

    std::cout << "Worst Fit: PASSED\n";
}

int main()
{

    std::cout << "\nMemoryLab Unit Tests\n";
    std::cout << "====================\n";

    testBasicAllocation();
    testAllocationFailure();
    testDeallocation();
    testDoubleDeallocation();
    testInvalidDeallocation();
    testCoalescing();
    testBestFit();
    testWorstFit();

    std::cout << "\nAll tests completed successfully!\n";

    return 0;
}
