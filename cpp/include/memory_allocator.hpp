
#ifndef MEMORY_ALLOCATOR_HPP
#define MEMORY_ALLOCATOR_HPP

#include <cstddef>
#include <vector>

class MemoryArena {
private:
    struct Block {
        std::size_t offset;
        std::size_t size;
        bool is_free;
    };

    std::vector<char> memory;
    std::size_t total_size;

    // Keeps track of free and allocated memory blocks.
    std::vector<Block> blocks;

public:
    explicit MemoryArena(std::size_t size);

    char* getMemory();
    std::size_t getCapacity() const;

    // First Fit allocation
    void* allocate(std::size_t size);
};

#endif
