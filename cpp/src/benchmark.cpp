
#include <iostream>
#include <chrono>
#include <vector>
#include <random>
#include "memory_allocator.hpp"

using namespace std;
using namespace chrono;

void benchmark(
    const string& strategy,
    int allocationCount
) {

    MemoryArena arena(1024 * 1024);

    vector<void*> allocations;

    mt19937 generator(42);
    uniform_int_distribution<int> distribution(16, 1024);

    int successful = 0;

    auto start = high_resolution_clock::now();

    for (int i = 0; i < allocationCount; i++) {

        size_t requestSize = distribution(generator);

        void* ptr = nullptr;

        if (strategy == "First Fit") {
            ptr = arena.allocate(requestSize);
        }
        else if (strategy == "Best Fit") {
            ptr = arena.allocateBestFit(requestSize);
        }
        else if (strategy == "Worst Fit") {
            ptr = arena.allocateWorstFit(requestSize);
        }

        if (ptr != nullptr) {
            successful++;
            allocations.push_back(ptr);
        }
    }

    auto stop = high_resolution_clock::now();

    auto duration =
        duration_cast<microseconds>(stop - start);

    cout << "\nStrategy: " << strategy << '\n';

    cout << "Successful allocations: "
         << successful << '\n';

    cout << "Failed allocations: "
         << allocationCount - successful << '\n';

    cout << "Execution time: "
         << duration.count() << " microseconds\n";
}


int main() {

    const int allocationCount = 5000;

    cout << "MemoryLab Benchmark\n";
    cout << "===================\n";

    benchmark("First Fit", allocationCount);
    benchmark("Best Fit", allocationCount);
    benchmark("Worst Fit", allocationCount);

    return 0;
}
