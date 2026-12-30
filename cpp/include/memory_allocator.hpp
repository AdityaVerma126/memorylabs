
#ifndef MEMORY_ALLOCATOR_HPP
#define MEMORY_ALLOCATOR_HPP

#include <cstddef>
#include <vector>

class MemoryArena {
private:
    std::vector<char> memory;
    std::size_t total_size;

public:
    explicit MemoryArena(std::size_t size);

    char* getMemory();
    std::size_t getCapacity() const;
};

#endif
