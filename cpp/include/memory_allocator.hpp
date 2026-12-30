
#ifndef MEMORY_ALLOCATOR_HPP
#define MEMORY_ALLOCATOR_HPP

#include <cstddef>
#include <vector>

class MemoryArena
{
private:
    struct Block
    {
        std::size_t offset;
        std::size_t size;
        bool is_free;
    };

    std::vector<char> memory;
    std::size_t total_size;
    std::vector<Block> blocks;

    // Common logic for allocating from a selected block.
    void *allocateFromBlock(std::size_t index,
                            std::size_t requested_size);

public:
    explicit MemoryArena(std::size_t size);

    char *getMemory();
    std::size_t getCapacity() const;

    void *allocate(std::size_t size);
    void *allocateBestFit(std::size_t size);
    void *allocateWorstFit(std::size_t size);

    bool deallocate(void *ptr);
    void displayMemory() const;

    // Memory Statistics
    std::size_t getTotalFreeMemory() const;
    std::size_t getLargestFreeBlock() const;
    std::size_t getAllocatedBlockCount() const;
};

#endif
