
#include "memory_allocator.hpp"

#include <iostream>
#include <vector>
#include <unordered_map>
#include <random>
#include <chrono>
#include <iomanip>
#include <string>
#include <fstream>
#include <cmath>
#include <algorithm>

constexpr std::size_t ARENA_SIZE = 1024 * 1024;
constexpr int TOTAL_OPERATIONS = 5000;
constexpr int BENCHMARK_RUNS = 30;

struct Operation {
    bool isAllocation;
    int id;
    std::size_t size;
};

struct TrialResult {
    int totalRequests = 0;
    int successfulAllocations = 0;
    int failedAllocations = 0;

    double allocationTimeMs = 0.0;

    std::size_t freeMemory = 0;
    std::size_t largestFreeBlock = 0;
    std::size_t allocatedBlocks = 0;

    double fragmentation = 0.0;
};

struct BenchmarkResult {
    std::string strategy;

    int totalRequests = 0;

    double successfulAllocations = 0.0;
    double failedAllocations = 0.0;

    double allocationTimeMs = 0.0;
    double allocationTimeStdDevMs = 0.0;

    double freeMemory = 0.0;
    double largestFreeBlock = 0.0;
    double allocatedBlocks = 0.0;

    double fragmentation = 0.0;

    int runs = BENCHMARK_RUNS;
};


// ==========================================
// GENERATE COMMON WORKLOAD
// ==========================================

std::vector<Operation> generateWorkload() {

    std::vector<Operation> operations;
    std::vector<int> activeIds;

    std::mt19937 generator(42);

    int nextId = 1;

    for (int i = 0; i < TOTAL_OPERATIONS; i++) {

        bool shouldAllocate =
            activeIds.empty() ||
            (generator() % 100 < 65);

        if (shouldAllocate) {

            std::size_t size =
                16 + (generator() % 1009);

            int id = nextId++;

            operations.push_back({
                true,
                id,
                size
            });

            activeIds.push_back(id);
        }
        else {

            std::size_t index =
                generator() % activeIds.size();

            int id = activeIds[index];

            operations.push_back({
                false,
                id,
                0
            });

            activeIds.erase(
                activeIds.begin() + index
            );
        }
    }

    return operations;
}


// ==========================================
// RUN ONE BENCHMARK TRIAL
// ==========================================

TrialResult runSingleTrial(
    const std::string& strategy,
    const std::vector<Operation>& operations
) {

    MemoryArena arena(ARENA_SIZE);

    std::unordered_map<int, void*> allocations;

    TrialResult result;

    for (const Operation& operation : operations) {

        if (operation.isAllocation) {

            result.totalRequests++;

            void* ptr = nullptr;

            const auto start =
                std::chrono::steady_clock::now();

            if (strategy == "First Fit") {
                ptr = arena.allocate(operation.size);
            }
            else if (strategy == "Best Fit") {
                ptr = arena.allocateBestFit(operation.size);
            }
            else if (strategy == "Worst Fit") {
                ptr = arena.allocateWorstFit(operation.size);
            }

            const auto end =
                std::chrono::steady_clock::now();

            result.allocationTimeMs +=
                std::chrono::duration<double, std::milli>(
                    end - start
                ).count();

            if (ptr != nullptr) {

                result.successfulAllocations++;

                allocations[operation.id] = ptr;
            }
            else {

                result.failedAllocations++;
            }
        }
        else {

            auto it = allocations.find(operation.id);

            if (it != allocations.end()) {

                arena.deallocate(it->second);

                allocations.erase(it);
            }
        }
    }

    // Collect final memory statistics.
    result.freeMemory = arena.getTotalFreeMemory();

    result.largestFreeBlock =
        arena.getLargestFreeBlock();

    result.allocatedBlocks =
        arena.getAllocatedBlockCount();

    if (result.freeMemory > 0) {

        result.fragmentation =
            (1.0 -
            static_cast<double>(result.largestFreeBlock) /
            result.freeMemory) * 100.0;
    }

    return result;
}


// ==========================================
// CALCULATE STATISTICAL RESULTS
// ==========================================

BenchmarkResult runBenchmark(
    const std::string& strategy,
    const std::vector<Operation>& workload
) {

    BenchmarkResult result;

    result.strategy = strategy;

    std::vector<double> executionTimes;

    double totalSuccessful = 0;
    double totalFailed = 0;
    double totalFreeMemory = 0;
    double totalLargestBlock = 0;
    double totalAllocatedBlocks = 0;
    double totalFragmentation = 0;

    // Warm-up run: excluded from reported results.
    runSingleTrial(strategy, workload);

    // Perform 30 independent measured runs.
    for (int i = 0; i < BENCHMARK_RUNS; i++) {

        TrialResult trial =
            runSingleTrial(strategy, workload);

        result.totalRequests = trial.totalRequests;

        executionTimes.push_back(
            trial.allocationTimeMs
        );

        totalSuccessful += trial.successfulAllocations;
        totalFailed += trial.failedAllocations;

        totalFreeMemory += trial.freeMemory;

        totalLargestBlock +=
            trial.largestFreeBlock;

        totalAllocatedBlocks +=
            trial.allocatedBlocks;

        totalFragmentation +=
            trial.fragmentation;
    }

    // Calculate averages.
    const double runCount = BENCHMARK_RUNS;

    result.successfulAllocations =
        totalSuccessful / runCount;

    result.failedAllocations =
        totalFailed / runCount;

    result.freeMemory =
        totalFreeMemory / runCount;

    result.largestFreeBlock =
        totalLargestBlock / runCount;

    result.allocatedBlocks =
        totalAllocatedBlocks / runCount;

    result.fragmentation =
        totalFragmentation / runCount;

    // Average execution time.
    double totalTime = 0;

    for (double time : executionTimes) {
        totalTime += time;
    }

    result.allocationTimeMs =
        totalTime / runCount;

    // Population standard deviation.
    double squaredDifferences = 0;

    for (double time : executionTimes) {

        double difference =
            time - result.allocationTimeMs;

        squaredDifferences +=
            difference * difference;
    }

    result.allocationTimeStdDevMs =
        std::sqrt(squaredDifferences / runCount);

    return result;
}


// ==========================================
// DISPLAY RESULTS
// ==========================================

void displayResult(const BenchmarkResult& result) {

    std::cout << "\n====================================\n";

    std::cout << "Strategy: "
              << result.strategy << '\n';

    std::cout << "====================================\n";

    std::cout << "Benchmark runs: "
              << result.runs << '\n';

    std::cout << "Allocation requests per run: "
              << result.totalRequests << '\n';

    std::cout << "Average successful allocations: "
              << result.successfulAllocations << '\n';

    std::cout << "Average failed allocations: "
              << result.failedAllocations << '\n';

    std::cout << std::fixed << std::setprecision(4);

    std::cout << "Average allocation time: "
              << result.allocationTimeMs << " ms\n";

    std::cout << "Execution time standard deviation: "
              << result.allocationTimeStdDevMs << " ms\n";

    std::cout << "Average free memory: "
              << result.freeMemory << " bytes\n";

    std::cout << "Average largest free block: "
              << result.largestFreeBlock << " bytes\n";

    std::cout << "Average allocated blocks: "
              << result.allocatedBlocks << '\n';

    std::cout << "Average external fragmentation: "
              << result.fragmentation << "%\n";
}


// ==========================================
// EXPORT JSON RESULTS
// ==========================================

void exportResults(
    const std::vector<BenchmarkResult>& results
) {

    std::ofstream file("web/benchmark_results.json");

    if (!file.is_open()) {

        std::cerr << "Could not export benchmark results.\n";

        return;
    }

    file << std::fixed << std::setprecision(6);

    file << "[\n";

    for (std::size_t i = 0; i < results.size(); i++) {

        const auto& result = results[i];

        file << "  {\n";

        file << "    \"strategy\": \""
             << result.strategy << "\",\n";

        file << "    \"runs\": "
             << result.runs << ",\n";

        file << "    \"totalRequests\": "
             << result.totalRequests << ",\n";

        file << "    \"successfulAllocations\": "
             << result.successfulAllocations << ",\n";

        file << "    \"failedAllocations\": "
             << result.failedAllocations << ",\n";

        file << "    \"allocationTimeMs\": "
             << result.allocationTimeMs << ",\n";

        file << "    \"allocationTimeStdDevMs\": "
             << result.allocationTimeStdDevMs << ",\n";

        file << "    \"freeMemory\": "
             << result.freeMemory << ",\n";

        file << "    \"largestFreeBlock\": "
             << result.largestFreeBlock << ",\n";

        file << "    \"allocatedBlocks\": "
             << result.allocatedBlocks << ",\n";

        file << "    \"fragmentation\": "
             << result.fragmentation << "\n";

        file << "  }";

        if (i + 1 < results.size()) {
            file << ",";
        }

        file << "\n";
    }

    file << "]\n";

    file.close();

    std::cout << "\nResults exported to "
              << "web/benchmark_results.json\n";
}


// ==========================================
// MAIN
// ==========================================

int main() {

    std::cout << "====================================\n";
    std::cout << "   MEMORYLAB STATISTICAL BENCHMARK\n";
    std::cout << "====================================\n";

    std::cout << "Arena size: "
              << ARENA_SIZE << " bytes\n";

    std::cout << "Operations per run: "
              << TOTAL_OPERATIONS << '\n';

    std::cout << "Measured runs per strategy: "
              << BENCHMARK_RUNS << '\n';

    // Generate one common workload.
    const std::vector<Operation> workload =
        generateWorkload();

    std::vector<BenchmarkResult> results;

    // Benchmark First Fit.
    results.push_back(
        runBenchmark("First Fit", workload)
    );

    // Benchmark Best Fit.
    results.push_back(
        runBenchmark("Best Fit", workload)
    );

    // Benchmark Worst Fit.
    results.push_back(
        runBenchmark("Worst Fit", workload)
    );

    // Display all results.
    for (const auto& result : results) {
        displayResult(result);
    }

    // Export JSON for frontend.
    exportResults(results);

    std::cout << "\n====================================\n";
    std::cout << "   BENCHMARK COMPLETED\n";
    std::cout << "====================================\n";

    return 0;
}
