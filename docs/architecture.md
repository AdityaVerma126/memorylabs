# MemoryLab – System Architecture

## 1. Project Overview

MemoryLab is a custom memory allocator implemented in C++17 with an interactive browser-based heap visualization.

The project demonstrates how dynamic memory allocation works internally and compares three allocation strategies:

- First Fit
- Best Fit
- Worst Fit

The allocator manages a fixed-size memory arena, tracks allocated and free blocks, supports deallocation and merges adjacent free blocks to reduce external fragmentation.

The C++ implementation is compiled to WebAssembly using Emscripten, allowing the allocator to execute inside a web browser.

## 2. High-Level System Architecture

MemoryLab consists of three primary layers:

1. **C++ Memory Management Layer:** Implements the memory arena, allocation algorithms, deallocation and fragmentation statistics.
2. **WebAssembly Integration Layer:** Exposes C++ allocator functionality to JavaScript.
3. **Frontend Visualization Layer:** Provides interactive allocation controls, heap visualization, statistics and benchmark results.

### Architecture Diagram

```text
              USER
               |
               v
       +------------------+
       |   Web Interface  |
       | HTML / CSS / JS  |
       +------------------+
               |
               v
       +------------------+
       | WebAssembly      |
       | JavaScript API   |
       | Emscripten       |
       +------------------+
               |
               v
       +------------------+
       |  C++ Allocator   |
       |                  |
       |  MemoryArena     |
       +------------------+
               |
       +-------+-------+
       |       |       |
       v       v       v
    First    Best    Worst
     Fit      Fit     Fit
       |       |       |
       +-------+-------+
               |
               v
       +------------------+
       | Memory Blocks    |
       |                  |
       | Offset           |
       | Size             |
       | Free / Allocated |
       +------------------+
               |
               v
       +------------------+
       | Statistics       |
       | Fragmentation    |
       | Free Memory      |
       | Largest Block    |
       +------------------+
```

## 3. C++ Memory Allocator Design

The central component is the `MemoryArena` class.

It manages a fixed-size memory region backed by a `std::vector<char>`.

### Internal Data Structures

Each memory block is represented by:

```cpp
struct Block {
    std::size_t offset;
    std::size_t size;
    bool is_free;
};
```

The allocator maintains:

- `memory`: Backing memory storage.
- `total_size`: Total capacity of the arena.
- `blocks`: Metadata describing the memory blocks.

### Memory Layout Example

Consider an arena with a capacity of 1024 bytes.

```text
Arena Capacity = 1024 Bytes

+---------+----------+----------+----------------+
| Block A | Block B  | Block C  | Free Space     |
+---------+----------+----------+----------------+
| 200 B   | 300 B    | 100 B    | 424 B          |
+---------+----------+----------+----------------+
| Used    | Used     | Used     | Free           |
+---------+----------+----------+----------------+
```

Each block records its starting offset, size and allocation status.

The allocator uses this metadata to identify suitable free blocks and manage memory reuse.

## 4. Allocation Strategies

### 4.1 First Fit

First Fit scans the block list from the beginning and selects the first free block large enough to satisfy the request.

**Algorithm:**

1. Start from the first block.
2. Check whether the block is free.
3. Check whether its size is sufficient.
4. Allocate from the first suitable block.
5. Split the remaining free space if necessary.
6. Return the allocated memory address.

**Time Complexity:** O(n) in the number of blocks.

### 4.2 Best Fit

Best Fit searches for the smallest free block that can satisfy the allocation request.

**Algorithm:**

1. Traverse all memory blocks.
2. Consider only free blocks large enough for the request.
3. Track the smallest suitable block.
4. Allocate memory from that block.
5. Split any remaining space.

**Time Complexity:** O(n).

### 4.3 Worst Fit

Worst Fit selects the largest available free block.

**Algorithm:**

1. Traverse all memory blocks.
2. Consider suitable free blocks.
3. Identify the largest free block.
4. Allocate memory from that block.
5. Split the remaining space.

**Time Complexity:** O(n).

## 5. Allocation and Block Splitting

When an allocation request is received, the allocator identifies a suitable free block.

If the free block is larger than the requested size, it is split into two blocks:

- An allocated block.
- A remaining free block.

Example:

```text
Before allocation:

+--------------------------------+
|          Free Block            |
|             500 B              |
+--------------------------------+

Request = 200 B

After allocation:

+----------------+---------------+
| Allocated      | Free          |
| 200 B          | 300 B         |
+----------------+---------------+
```

The `allocateFromBlock()` helper performs this operation.

## 6. Deallocation and Coalescing

Deallocation releases an allocated block and marks it as free.

MemoryLab also implements adjacent free-block coalescing.

When a block is released:

1. Validate the supplied pointer.
2. Find the corresponding allocated block.
3. Mark the block as free.
4. Merge with the next block if it is free.
5. Merge with the previous block if it is free.

### Coalescing Example

Before deallocation:

```text
+-----------+-----------+-----------+
| Allocated | Allocated | Free      |
| 200 B     | 300 B     | 524 B     |
+-----------+-----------+-----------+
```

After releasing the second block:

```text
+-----------+-----------------------+
| Allocated | Free                  |
| 200 B     | 824 B                 |
+-----------+-----------------------+
```

Coalescing reduces external fragmentation by combining adjacent free regions.

## 7. Fragmentation Analysis

MemoryLab calculates external fragmentation using:

```text
Fragmentation (%) =

(1 - Largest Free Block / Total Free Memory) * 100
```

The allocator also tracks:

- Total free memory.
- Largest free block.
- Number of allocated blocks.
- Fragmentation percentage.

A lower fragmentation value indicates that free memory is concentrated in fewer, larger regions.

## 8. WebAssembly Integration

Emscripten compiles the C++ allocator into WebAssembly.

The `wasm_bindings.cpp` file exposes allocator operations to JavaScript.

The browser can invoke:

- Arena initialization.
- First Fit allocation.
- Best Fit allocation.
- Worst Fit allocation.
- Memory deallocation.

This allows the actual C++ allocator to execute in the browser rather than implementing allocation logic entirely in JavaScript.

## 9. Frontend Visualization

The frontend is implemented using HTML, CSS and JavaScript.

Its responsibilities include:

- Providing allocation and deallocation controls.
- Selecting allocation strategies.
- Displaying memory blocks visually.
- Maintaining allocation history.
- Displaying memory utilization and fragmentation statistics.
- Loading and displaying benchmark results.

The frontend communicates with the WebAssembly module and maintains corresponding visualization state.

## 10. Benchmarking Architecture

The native C++ benchmark program compares First Fit, Best Fit and Worst Fit.

The benchmark:

- Uses a common generated workload.
- Creates a fresh arena for each strategy and run.
- Performs one warm-up run per strategy.
- Executes 30 measured runs.
- Measures allocation-call execution time.
- Calculates mean allocation time and population standard deviation.
- Exports results to `web/benchmark_results.json`.

The frontend loads the generated JSON and displays comparative benchmark charts.

## 11. Technology Stack

| Component | Technology |
|---|---|
| Core allocator | C++17 |
| Memory storage | std::vector |
| Build system | CMake |
| WebAssembly compiler | Emscripten |
| Frontend | HTML, CSS, JavaScript |
| Benchmarking | Native C++ |
| Testing | C++ assertions and CTest |
| Version control | Git and GitHub |

## 12. Design Limitations

The current implementation is an educational custom allocator rather than a production replacement for system memory allocation.

Its current design uses:

- A fixed-capacity arena.
- Linear block-list searches.
- Explicit deallocation.
- A single allocator state.
- No thread-safety guarantees.

These design choices make the allocation strategies and fragmentation behavior easier to understand and visualize.

## 13. Future Improvements

Potential future extensions include:

- Memory alignment support.
- Buddy allocation.
- Free-list based allocation.
- Multithreaded allocator support.
- More detailed allocation profiling.
- Additional workload comparisons.

