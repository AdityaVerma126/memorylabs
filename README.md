# MemoryLab

**A Custom C++ Memory Allocator with Interactive Heap Visualization**

MemoryLab is a systems programming project that implements a memory allocator in C++ and visualizes its behavior through a browser-based interface powered by WebAssembly.

The project demonstrates how allocation strategies manage free memory blocks, how deallocation and coalescing work, and how allocation choices affect external fragmentation and performance.

## Application Preview

### Main Dashboard

![MemoryLab Dashboard](assets/screenshots/dashboard.png)

### Memory Visualization

![Memory Visualization](assets/screenshots/memory-visualization.png)

### Benchmark Dashboard

![Benchmark Dashboard](assets/screenshots/benchmark-dashboard.png)

### Allocation History

![Allocation History](assets/screenshots/allocation-history.png)

## Project Goals

- Implement and compare classic dynamic memory allocation strategies.
- Understand block splitting, deallocation, and free-block coalescing.
- Visualize the allocator's memory layout interactively.
- Measure allocation performance using repeatable workloads.
- Connect a native C++ implementation to a web interface using WebAssembly.

## Features

### C++ Allocator

- **First Fit** — selects the first free block large enough for a request.
- **Best Fit** — selects the smallest free block that can satisfy a request.
- **Worst Fit** — selects the largest available free block.
- Block splitting when an allocation uses only part of a free block.
- Deallocation with adjacent free-block coalescing.
- Pointer validation and double-free protection.
- Memory statistics: total free memory, largest contiguous free block, and allocated-block count.

### Interactive Web Visualization

- Visual representation of allocated and free memory blocks.
- Allocation controls for selecting a strategy and request size.
- Deallocation controls using allocation IDs.
- Memory capacity, allocated memory, free memory, and allocation-count indicators.
- Utilization and external-fragmentation analytics.
- Operation history.
- Benchmark dashboard loading results exported by the C++ benchmark.

### WebAssembly Integration

The C++ allocator is compiled to WebAssembly with Emscripten. The browser calls the compiled allocator for allocation and deallocation operations, while JavaScript renders the memory layout.

**Architecture note:** C++ performs the actual allocation decisions. The frontend currently maintains a parallel representation of block metadata for visualization.

### Benchmarking

The benchmark runs the same generated workload against First Fit, Best Fit, and Worst Fit.

Current configuration:

- Arena size: 1 MiB
- Operations per run: 5,000
- Measured runs per strategy: 30
- One warm-up run per strategy, excluded from reported measurements
- Allocation execution time and population standard deviation
- Final free memory, largest free block, allocated blocks, and external fragmentation

Results are exported to `web/benchmark_results.json` for the dashboard.

Benchmark timings depend on hardware, operating-system scheduling, compiler settings, and background activity. Treat them as measurements of this implementation and workload, not universal rankings of the algorithms.

## Architecture

```text
MemoryLab/
├── assets/
│   └── screenshots/
├── cpp/
│   ├── include/
│   │   └── memory_allocator.hpp
│   ├── src/
│   │   ├── main.cpp
│   │   ├── memory_allocator.cpp
│   │   ├── benchmark.cpp
│   │   └── wasm_bindings.cpp
│   ├── tests/
│   │   └── allocator_tests.cpp
│   └── CMakeLists.txt
│
├── web/
│   ├── index.html
│   ├── style.css
│   ├── app.js
│   ├── memory_allocator.js
│   ├── memory_allocator.wasm
│   └── benchmark_results.json
│
├── docs/
│   ├── architecture.md
│   ├── algorithms.md
│   └── benchmark.md
│
├── README.md
└── .gitignore
```

## Requirements

- A C++17-compatible compiler
- CMake
- Python 3 (for serving the frontend locally)
- Emscripten SDK (for rebuilding the WebAssembly module)

## Build the Native C++ Project

Run from the project root:

```bash
cmake -S cpp -B build
cmake --build build
```

Run the allocator tests:

```bash
cd build
ctest --output-on-failure
cd ..
```

Run the native allocator demonstration:

```bash
./build/memory_lab
```

## Run the Benchmark

Run from the project root:

```bash
./build/memory_benchmark
```

The benchmark writes its results to `web/benchmark_results.json`.

Inspect the exported data:

```bash
cat web/benchmark_results.json
```

Run the benchmark again whenever you want to refresh the dashboard data.

## Build the WebAssembly Module

With Emscripten available in your shell, run from the project root:

```bash
em++ cpp/src/memory_allocator.cpp cpp/src/wasm_bindings.cpp \
  -I cpp/include \
  --bind \
  -sMODULARIZE=1 \
  -sEXPORT_NAME=createMemoryLabModule \
  -sENVIRONMENT=web \
  -sALLOW_MEMORY_GROWTH=1 \
  -o web/memory_allocator.js
```

This generates the JavaScript loader and the corresponding `.wasm` module in `web/`.

## Run the Web Application

From the project root:

```bash
cd web
python3 -m http.server 8000
```

Open http://localhost:8000.

The frontend uses `fetch()` to load `benchmark_results.json`, so serve it over HTTP rather than opening `index.html` directly using a `file://` URL.

## Understanding External Fragmentation

MemoryLab uses this metric:

\[
\text{External Fragmentation} =
\left(1-\frac{\text{Largest Free Block}}{\text{Total Free Memory}}\right)\times100
\]

A higher value means free memory is more dispersed across smaller non-contiguous blocks.

When total free memory is zero, the metric is not meaningful; the current implementation reports zero in that case.

## Benchmark Interpretation

The benchmark compares strategies using an identical sequence of allocation and deallocation operations. Each strategy starts with a fresh arena for each trial.

The reported allocation time measures time spent inside the allocation strategy call. It does not include deallocation time, workload generation, or complete application runtime.

The reported standard deviation is the population standard deviation across measured runs. A lower value indicates less timing variation in those runs.

## Development Roadmap

Potential future improvements include:

1. Add correct memory-alignment support.
2. Explore free-list-based allocation.
3. Implement additional allocation strategies such as Buddy Allocation.
4. Expand benchmark workloads with different allocation sizes and lifetimes.
5. Explore multithreaded allocator support.

## Technical Documentation

Detailed documentation is available in the `docs/` directory:

- [System Architecture](docs/architecture.md)
- [Allocation Algorithms](docs/algorithms.md)
- [Benchmark Analysis](docs/benchmark.md)

## Learning Outcomes

This project provides hands-on experience with:

- C++ classes, pointers, and memory management
- Dynamic allocation strategies and block metadata
- Memory fragmentation and coalescing
- Complexity and performance measurement
- CMake and automated testing
- Emscripten and WebAssembly
- JavaScript-to-C++ integration
- Building an interactive systems visualization

## License

Add a license before distributing or accepting contributions. Until a license is selected, the project should be treated as having no explicit open-source reuse license.