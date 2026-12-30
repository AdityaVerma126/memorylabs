
#include <emscripten/bind.h>
#include "memory_allocator.hpp"

using namespace emscripten;

// Create one allocator instance for the browser.
MemoryArena* arena = nullptr;

// Initialize the memory arena.
void initializeArena(std::size_t size) {

    delete arena;

    arena = new MemoryArena(size);
}

// First Fit
int allocateFirstFit(std::size_t size) {

    if (arena == nullptr) {
        return -1;
    }

    void* ptr = arena->allocate(size);

    if (ptr == nullptr) {
        return -1;
    }

    return static_cast<int>(
        static_cast<char*>(ptr) - arena->getMemory()
    );
}

// Best Fit
int allocateBestFit(std::size_t size) {

    if (arena == nullptr) {
        return -1;
    }

    void* ptr = arena->allocateBestFit(size);

    if (ptr == nullptr) {
        return -1;
    }

    return static_cast<int>(
        static_cast<char*>(ptr) - arena->getMemory()
    );
}

// Worst Fit
int allocateWorstFit(std::size_t size) {

    if (arena == nullptr) {
        return -1;
    }

    void* ptr = arena->allocateWorstFit(size);

    if (ptr == nullptr) {
        return -1;
    }

    return static_cast<int>(
        static_cast<char*>(ptr) - arena->getMemory()
    );
}

// Release memory using its offset.
bool deallocateMemory(int offset) {

    if (arena == nullptr || offset < 0) {
        return false;
    }

    char* ptr = arena->getMemory() + offset;

    return arena->deallocate(ptr);
}

// Expose functions to JavaScript.
EMSCRIPTEN_BINDINGS(memory_lab_module) {

    function("initializeArena", &initializeArena);

    function("allocateFirstFit", &allocateFirstFit);
    function("allocateBestFit", &allocateBestFit);
    function("allocateWorstFit", &allocateWorstFit);

    function("deallocateMemory", &deallocateMemory);
}
