# MemoryLab – Benchmark Analysis

## 1. Objective

The objective of the MemoryLab benchmark is to compare three memory allocation strategies:

- First Fit
- Best Fit
- Worst Fit

The comparison focuses on allocation execution time, external fragmentation, available free memory and allocation success.

The benchmark helps demonstrate how different block-selection strategies affect allocator performance under the same workload.

## 2. Benchmark Configuration

| Parameter | Configuration |
|---|---:|
| Arena size | 1 MB (1,048,576 bytes) |
| Total workload operations | 5,000 |
| Measured runs per strategy | 30 |
| Warm-up runs per strategy | 1 |
| Allocation strategies | 3 |
| Workload | Common generated workload |

Each strategy uses a fresh memory arena for each run.

A common generated workload is used so that the strategies can be compared under equivalent allocation requests.

One warm-up run is excluded from the measured results.

## 3. Measurement Methodology

The benchmark follows these steps:

1. Generate a common allocation workload.
2. Initialize a fresh memory arena for the selected strategy.
3. Execute one warm-up run.
4. Execute 30 measured runs.
5. Measure allocation-call execution time.
6. Calculate mean execution time and population standard deviation.
7. Collect memory statistics after the workload.
8. Export the results to `web/benchmark_results.json`.

**Timing scope:** The measured allocation time covers allocation-call execution. Workload generation and deallocation execution are excluded from the timing measurement.

## 4. Performance Metrics

### 4.1 Mean Allocation Time

The average allocation execution time across the measured runs.

\[
\text{Mean} = \frac{1}{N}\sum_{i=1}^{N}t_i
\]

Where:

- \(N\) is the number of measured runs.
- \(t_i\) is the allocation time for run \(i\).

A lower value indicates faster allocation execution for the tested workload.

### 4.2 Standard Deviation

Standard deviation measures variation in allocation execution time.

\[
\sigma = \sqrt{\frac{1}{N}\sum_{i=1}^{N}(t_i-\mu)^2}
\]

Where:

- \(\mu\) is the mean allocation time.
- \(N\) is the number of measured runs.

A lower standard deviation indicates more consistent measured execution times.

### 4.3 External Fragmentation

MemoryLab calculates fragmentation as:

\[
F = \left(1-\frac{L}{T}\right)\times100
\]

Where:

- \(L\) = Largest free block.
- \(T\) = Total free memory.

A lower fragmentation percentage indicates that a larger proportion of free memory is available in the largest contiguous free region.

### 4.4 Other Metrics

The benchmark also records:

- Total allocation requests.
- Successful allocations.
- Failed allocations.
- Total free memory.
- Largest free block.
- Number of allocated blocks.

## 5. Experimental Results

The following results were obtained from the 30-run benchmark.

### 5.1 Allocation Performance

| Strategy | Mean Allocation Time |
|---|---:|
| First Fit | 5.663457 ms |
| Best Fit | 8.868313 ms |
| Worst Fit | 9.002650 ms |

First Fit achieved the lowest mean allocation time in this experiment.

### 5.2 Execution-Time Standard Deviation

| Strategy | Standard Deviation |
|---|---:|
| First Fit | 0.675637 ms |
| Best Fit | 0.071591 ms |
| Worst Fit | 0.067331 ms |

Worst Fit had the lowest measured standard deviation, followed closely by Best Fit.

First Fit showed greater variation in execution time across the measured runs.

### 5.3 Fragmentation

| Strategy | Fragmentation |
|---|---:|
| First Fit | 11.946543% |
| Best Fit | 5.779814% |
| Worst Fit | 99.660937% |

Best Fit achieved the lowest fragmentation in this workload.

Worst Fit produced the highest fragmentation.

### 5.4 Memory Statistics

| Metric | First Fit | Best Fit | Worst Fit |
|---|---:|---:|---:|
| Total requests | 3207 | 3207 | 3207 |
| Successful allocations | 3207 | 3207 | 3207 |
| Failed allocations | 0 | 0 | 0 |
| Total free memory | 317640 B | 317640 B | 317640 B |
| Largest free block | 279693 B | 299281 B | 1077 B |
| Allocated blocks | 1414 | 1414 | 1414 |

All three strategies successfully handled the reported allocation requests.

## 6. Results Interpretation

### First Fit

First Fit achieved the fastest mean allocation time.

Its sequential search can stop as soon as it finds a suitable free block, reducing the amount of searching required in many cases.

However, its fragmentation was higher than Best Fit in this experiment.

### Best Fit

Best Fit achieved the lowest fragmentation.

By selecting the smallest suitable free block, it left the largest free region at the end of the tested workload.

However, it had a higher mean allocation time because it examines the block list to identify the best candidate.

### Worst Fit

Worst Fit had the highest fragmentation in this experiment.

Selecting the largest free block did not produce the best final memory layout for this particular workload.

It also had the highest mean allocation time among the three strategies.

## 7. Overall Comparison

| Metric | Best Result |
|---|---|
| Lowest mean allocation time | First Fit |
| Lowest fragmentation | Best Fit |
| Lowest timing standard deviation | Worst Fit |
| Fewest failed allocations | All three (0) |

The experiment demonstrates that allocation speed, fragmentation and timing consistency are different performance characteristics.

An allocator that performs well in one metric does not necessarily perform well in all others.

## 8. Benchmark Limitations

The results should be interpreted within the scope of the benchmark.

Important limitations include:

1. Results depend on the generated allocation workload.
2. Measurements can vary with hardware and system activity.
3. Only one arena size and workload configuration were tested.
4. The benchmark measures allocation-call execution time, not the complete application execution time.
5. The reported fragmentation is a final-state measurement and does not describe every intermediate memory state.
6. The results do not establish that one strategy is universally superior.

Additional experiments with different allocation sizes, lifetimes and workload patterns could provide a broader comparison.

## 9. Conclusion

The benchmark demonstrates the trade-offs between First Fit, Best Fit and Worst Fit.

For the tested workload:

- First Fit provided the fastest allocation execution.
- Best Fit provided the lowest external fragmentation.
- Worst Fit showed the lowest timing variation but the highest fragmentation.

These observations highlight why memory allocator selection depends on workload characteristics and application requirements.

The benchmark results are exported as JSON and displayed through the MemoryLab frontend dashboard.