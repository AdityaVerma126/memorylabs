
#include "memory_allocator.hpp"

MemoryArena::MemoryArena(std::size_t size)
    : memory(size), total_size(size) {
}

char* MemoryArena::getMemory() {
    return memory.data();
}

std::size_t MemoryArena::getCapacity() const {
    return total_size;
}
