
#include "memory_allocator.hpp"

MemoryArena::MemoryArena(std::size_t size)
    : memory(size), total_size(size) {

    // Initially, the entire arena is one free block.
    if (size > 0) {
        blocks.push_back({0, size, true});
    }
}

char* MemoryArena::getMemory() {
    return memory.data();
}

std::size_t MemoryArena::getCapacity() const {
    return total_size;
}

void* MemoryArena::allocate(std::size_t requested_size) {

    // Zero-byte allocation is not supported.
    if (requested_size == 0) {
        return nullptr;
    }

    // Search blocks from the beginning.
    for (std::size_t i = 0; i < blocks.size(); i++) {

        Block& block = blocks[i];

        // First free block large enough.
        if (block.is_free && block.size >= requested_size) {

            std::size_t remaining_size =
                block.size - requested_size;

            std::size_t allocated_offset = block.offset;

            // Mark the selected block as allocated.
            block.size = requested_size;
            block.is_free = false;

            // Create a new free block if space remains.
            if (remaining_size > 0) {
                Block remaining_block = {
                    allocated_offset + requested_size,
                    remaining_size,
                    true
                };

                blocks.insert(
                    blocks.begin() + i + 1,
                    remaining_block
                );
            }

            return memory.data() + allocated_offset;
        }
    }

    // No suitable free block found.
    return nullptr;
}
