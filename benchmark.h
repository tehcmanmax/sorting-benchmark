#ifndef BENCHMARK_H
#define BENCHMARK_H

#include <algorithm>
#include <chrono>
#include <vector>

struct BenchmarkResult {
    double milliseconds;
    bool sorted;
};

// Runs one sorting function and measures how long it takes.
// The dataset is copied before the clock starts and checked after it stops,
// so only the sorting itself is measured.
template <typename T>
BenchmarkResult runBenchmark(void (*sortFunction)(std::vector<T>&),
                             const std::vector<T>& dataset) {
    std::vector<T> copy = dataset;

    const auto start = std::chrono::steady_clock::now();
    sortFunction(copy);
    const auto end = std::chrono::steady_clock::now();

    const std::chrono::duration<double, std::milli> elapsed = end - start;
    return {elapsed.count(), std::is_sorted(copy.begin(), copy.end())};
}

#endif
