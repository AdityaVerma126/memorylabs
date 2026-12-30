
#include "memory_allocator.hpp"
#include <iostream>
#include <cstdint>
MemoryArena::MemoryArena(std::size_t size)
    : memory(size), total_size(size)
{

    // Initially, the entire arena is one free block.
    if (size > 0)
    {
        blocks.push_back({0, size, true});
    }
}

char *MemoryArena::getMemory()
{
    return memory.data();
}

std::size_t MemoryArena::getCapacity() const
{
    return total_size;
}

void *MemoryArena::allocateFromBlock(
    std::size_t index,

    std::size_t requested_size)
{

    Block &block = blocks[index];

    std::size_t remaining_size =
        block.size - requested_size;

    std::size_t allocated_offset = block.offset;

    // Mark the selected block as allocated.
    block.size = requested_size;
    block.is_free = false;

    // Split the block if unused space remains.
    if (remaining_size > 0)
    {

        Block remaining_block = {
            allocated_offset + requested_size,
            remaining_size,
            true};

        blocks.insert(
            blocks.begin() + index + 1,
            remaining_block);
    }

    return memory.data() + allocated_offset;
}

// FIRST FIT
void *MemoryArena::allocate(std::size_t requested_size)
{

    if (requested_size == 0)
    {
        return nullptr;
    }

    for (std::size_t i = 0; i < blocks.size(); i++)
    {

        if (blocks[i].is_free &&
            blocks[i].size >= requested_size)
        {

            return allocateFromBlock(i, requested_size);
        }
    }

    return nullptr;
}

// BEST FIT
void *MemoryArena::allocateBestFit(
    std::size_t requested_size)
{

    if (requested_size == 0)
    {
        return nullptr;
    }

    std::size_t best_index = blocks.size();
    std::size_t smallest_size = total_size + 1;

    for (std::size_t i = 0; i < blocks.size(); i++)
    {

        if (blocks[i].is_free &&
            blocks[i].size >= requested_size &&
            blocks[i].size < smallest_size)
        {

            smallest_size = blocks[i].size;
            best_index = i;
        }
    }

    if (best_index == blocks.size())
    {
        return nullptr;
    }

    return allocateFromBlock(best_index, requested_size);
}

// WORST FIT
void *MemoryArena::allocateWorstFit(
    std::size_t requested_size)
{

    if (requested_size == 0)
    {
        return nullptr;
    }

    std::size_t worst_index = blocks.size();
    std::size_t largest_size = 0;

    for (std::size_t i = 0; i < blocks.size(); i++)
    {

        if (blocks[i].is_free &&
            blocks[i].size >= requested_size &&
            blocks[i].size > largest_size)
        {

            largest_size = blocks[i].size;
            worst_index = i;
        }
    }

    if (worst_index == blocks.size())
    {
        return nullptr;
    }

    return allocateFromBlock(worst_index, requested_size);
}

bool MemoryArena::deallocate(void *ptr)
{
    if (ptr == nullptr)
    {
        return false;
    }

    char *address = static_cast<char *>(ptr);
    char *start = memory.data();

    // Convert pointers to integer addresses.
    std::uintptr_t addressValue =
        reinterpret_cast<std::uintptr_t>(address);

    std::uintptr_t startValue =
        reinterpret_cast<std::uintptr_t>(start);

    // Validate that the pointer belongs to this arena.
    if (addressValue < startValue ||
        addressValue - startValue >= total_size)
    {
        return false;
    }

    // Calculate the offset after validation.
    std::size_t offset =
        static_cast<std::size_t>(addressValue - startValue);

    // Find the allocated block.
    for (std::size_t i = 0; i < blocks.size(); i++)
    {
        Block &block = blocks[i];

        if (block.offset == offset && !block.is_free)
        {
            // Mark it as free.
            block.is_free = true;

            // Merge with the next block if it is free.
            if (i + 1 < blocks.size() &&
                blocks[i + 1].is_free)
            {
                block.size += blocks[i + 1].size;

                blocks.erase(blocks.begin() + i + 1);
            }

            // Merge with the previous block if it is free.
            if (i > 0 && blocks[i - 1].is_free)
            {
                blocks[i - 1].size += block.size;

                blocks.erase(blocks.begin() + i);
            }

            return true;
        }
    }

    // Invalid pointer or double deallocation.
    return false;
}

void MemoryArena::displayMemory() const
{

    std::cout << "\nMemory Layout:\n";
    std::cout << "-----------------------------\n";

    for (const Block &block : blocks)
    {

        std::cout << "Offset: " << block.offset
                  << " | Size: " << block.size
                  << " | Status: ";

        if (block.is_free)
        {
            std::cout << "FREE";
        }
        else
        {
            std::cout << "ALLOCATED";
        }

        std::cout << '\n';
    }

    std::cout << "-----------------------------\n";
}
std::size_t MemoryArena::getTotalFreeMemory() const
{
    std::size_t totalFree = 0;

    for (const auto &block : blocks)
    {
        if (block.is_free)
        {
            totalFree += block.size;
        }
    }

    return totalFree;
}

std::size_t MemoryArena::getLargestFreeBlock() const
{
    std::size_t largest = 0;

    for (const auto &block : blocks)
    {
        if (block.is_free && block.size > largest)
        {
            largest = block.size;
        }
    }

    return largest;
}

std::size_t MemoryArena::getAllocatedBlockCount() const
{
    std::size_t count = 0;

    for (const auto &block : blocks)
    {
        if (!block.is_free)
        {
            count++;
        }
    }

    return count;
}