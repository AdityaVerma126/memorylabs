# MemoryLab – Allocation Algorithms

## 1. Introduction

MemoryLab implements three dynamic memory allocation strategies:

1. First Fit
2. Best Fit
3. Worst Fit

All three strategies operate on the same memory arena and block metadata structure.

Each block contains:

- `offset`: Starting position within the arena.
- `size`: Size of the memory block.
- `is_free`: Indicates whether the block is available.

The allocation strategies differ in how they select a suitable free block.

---

## 2. First Fit Allocation

### Concept

First Fit selects the first free block that is large enough to satisfy the allocation request.

It searches the block list sequentially from the beginning.

### Pseudocode

```text
FIRST_FIT(requested_size):

    FOR each block in blocks:

        IF block is free AND block.size >= requested_size:

            Allocate memory from this block

            IF remaining space exists:
                Split the block

            RETURN allocated address

    RETURN NULL
```

### Example

Suppose the free blocks are:

| Offset | Size |
|---:|---:|
| 0 | 100 B |
| 200 | 400 B |
| 700 | 250 B |

Request: 200 bytes.

First Fit selects the 400-byte block at offset 200.

After allocation:

- Allocated: 200 bytes.
- Remaining free space: 200 bytes.

### Complexity

- Best case: O(1)
- Worst case: O(n)
- Auxiliary search space: O(1)

---

## 3. Best Fit Allocation

### Concept

Best Fit selects the smallest free block that is large enough to satisfy the request.

It examines all suitable blocks before selecting one.

### Pseudocode

```text
BEST_FIT(requested_size):

    best_index = INVALID
    smallest_size = INFINITY

    FOR each block in blocks:

        IF block is free AND block.size >= requested_size:

            IF block.size < smallest_size:

                smallest_size = block.size
                best_index = current index

    IF best_index is valid:

        Allocate memory from best_index

        IF remaining space exists:
            Split the block

        RETURN allocated address

    RETURN NULL
```

### Example

Free blocks:

| Offset | Size |
|---:|---:|
| 0 | 500 B |
| 600 | 300 B |
| 1000 | 200 B |

Request: 180 bytes.

Best Fit selects the 200-byte block at offset 1000.

Remaining free space: 20 bytes.

### Complexity

- Best case: O(n)
- Worst case: O(n)
- Auxiliary search space: O(1)

---

## 4. Worst Fit Allocation

### Concept

Worst Fit selects the largest available free block.

The objective is to leave a relatively large remaining free block after allocation.

### Pseudocode

```text
WORST_FIT(requested_size):

    worst_index = INVALID
    largest_size = 0

    FOR each block in blocks:

        IF block is free AND block.size >= requested_size:

            IF block.size > largest_size:

                largest_size = block.size
                worst_index = current index

    IF worst_index is valid:

        Allocate memory from worst_index

        IF remaining space exists:
            Split the block

        RETURN allocated address

    RETURN NULL
```

### Example

Free blocks:

| Offset | Size |
|---:|---:|
| 0 | 500 B |
| 600 | 300 B |
| 1000 | 200 B |

Request: 180 bytes.

Worst Fit selects the 500-byte block at offset 0.

Remaining free space: 320 bytes.

### Complexity

- Best case: O(n)
- Worst case: O(n)
- Auxiliary search space: O(1)

---

## 5. Comparison of Allocation Strategies

| Property | First Fit | Best Fit | Worst Fit |
|---|---|---|---|
| Selection | First suitable block | Smallest suitable block | Largest suitable block |
| Search | Sequential | Entire block list | Entire block list |
| Worst-case search | O(n) | O(n) | O(n) |
| Search space | O(1) | O(1) | O(1) |
| Main objective | Fast selection | Minimize immediate leftover | Preserve a large leftover |

No strategy is universally optimal. Performance and fragmentation depend on the workload and memory allocation patterns.

---

## 6. Block Splitting

When a free block is larger than the requested allocation size, MemoryLab splits it.

For example:

```text
Initial free block: 600 bytes
Allocation request: 200 bytes

Before:

+--------------------------------+
|           Free: 600 B          |
+--------------------------------+

After:

+----------------+---------------+
| Allocated      | Free          |
| 200 B          | 400 B         |
+----------------+---------------+
```

The allocator updates block metadata:

1. Changes the original block size to the requested size.
2. Marks the original block as allocated.
3. Creates a new free block for the remaining space.
4. Inserts the new block into the block list.

---

## 7. Deallocation

Deallocation releases previously allocated memory.

### Pseudocode

```text
DEALLOCATE(pointer):

    IF pointer is NULL:
        RETURN FALSE

    Validate pointer belongs to arena

    Find block whose starting address matches pointer

    IF no matching allocated block exists:
        RETURN FALSE

    Mark block as free

    Merge with next block if free

    Merge with previous block if free

    RETURN TRUE
```

MemoryLab also protects against:

- Null-pointer deallocation.
- Pointers outside the arena.
- Pointers that do not identify the beginning of an allocated block.
- Double-free attempts.

---

## 8. Adjacent Block Coalescing

External fragmentation occurs when free memory is divided into separate non-contiguous regions.

MemoryLab merges adjacent free blocks during deallocation.

### Example

Before coalescing:

```text
+-----------+-----------+-----------+
| Free      | Free      | Allocated |
| 100 B     | 200 B     | 300 B     |
+-----------+-----------+-----------+
```

After coalescing:

```text
+-----------------------+-----------+
| Free: 300 B           | Allocated |
|                       | 300 B     |
+-----------------------+-----------+
```

### Benefits

- Reduces the number of separate free blocks.
- Makes larger allocations possible.
- Reduces external fragmentation.
- Improves memory reuse.

The allocator performs merging with both neighboring blocks when possible.

---

## 9. Fragmentation Metric

MemoryLab measures external fragmentation using:

```text
Fragmentation (%) =
(1 - Largest Free Block / Total Free Memory) * 100
```

### Example

Suppose:

- Total free memory = 1000 bytes.
- Largest free block = 400 bytes.

Then:

```text
Fragmentation = (1 - 400/1000) * 100

               = 60%
```

A higher value indicates that free memory is spread across smaller blocks.

If total free memory is zero, fragmentation should be treated as zero to avoid division by zero.

---

## 10. Key Implementation Helper

MemoryLab uses a shared helper:

```cpp
void* allocateFromBlock(
    std::size_t index,
    std::size_t requested_size
);
```

This helper handles:

- Marking the selected block as allocated.
- Updating its size.
- Splitting the remaining free space.
- Returning the corresponding memory address.

Sharing this logic avoids duplicating block-splitting code across the three allocation strategies.

---

## 11. Conclusion

First Fit, Best Fit and Worst Fit demonstrate different approaches to selecting free memory blocks.

MemoryLab makes these differences observable through interactive heap visualization and benchmark comparisons.

The project also demonstrates how splitting, deallocation and coalescing influence memory utilization and external fragmentation.