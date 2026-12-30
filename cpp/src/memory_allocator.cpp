
#include "memory_allocator.hpp"
#include <iostream>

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

bool MemoryArena::deallocate(void* ptr) {

    if (ptr == nullptr) {
        return false;
    }

    char* address = static_cast<char*>(ptr);
    char* start = memory.data();

    // Make sure the pointer belongs to this arena.
    if (address < start ||
        address >= start + total_size) {
        return false;
    }

    std::size_t offset =
        static_cast<std::size_t>(address - start);

    // Find the allocated block.
    for (std::size_t i = 0; i < blocks.size(); i++) {

        Block& block = blocks[i];

        if (block.offset == offset && !block.is_free) {

            // Mark it as free.
            block.is_free = true;

            // Merge with the next block if it is free.
            if (i + 1 < blocks.size() &&
                blocks[i + 1].is_free) {

                block.size += blocks[i + 1].size;

                blocks.erase(blocks.begin() + i + 1);
            }

            // Merge with the previous block if it is free.
            if (i > 0 && blocks[i - 1].is_free) {

                blocks[i - 1].size += block.size;

                blocks.erase(blocks.begin() + i);
            }

            return true;
        }
    }

    // Pointer was not the start of an allocated block.
    return false;
}


void MemoryArena::displayMemory() const {

    std::cout << "\nMemory Layout:\n";
    std::cout << "-----------------------------\n";

    for (const Block& block : blocks) {

        std::cout << "Offset: " << block.offset
                  << " | Size: " << block.size
                  << " | Status: ";

        if (block.is_free) {
            std::cout << "FREE";
        } else {
            std::cout << "ALLOCATED";
        }

        std::cout << '\n';
    }

    std::cout << "-----------------------------\n";
}
