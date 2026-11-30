#include <cstddef>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "benchmark.h"
#include "sorting.h"

enum class InputType { Random = 1, Sorted = 2, Reversed = 3 };

struct Algorithm {
    std::string name;
    void (*sort)(std::vector<int>&);
    bool quadratic;  // O(n^2) unless the input is already sorted
};

const int MAX_SIZE = 10000000;
const int SLOW_SIZE = 100000;

// Asks until the user enters a whole number between min and max.
// Returns false if the input ends (e.g. Ctrl+D).
bool readNumber(int min, int max, int& result) {
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) {
            return false;
        }
        std::istringstream stream(line);
        int value;
        std::string rest;
        if (stream >> value && !(stream >> rest) && value >= min && value <= max) {
            result = value;
            return true;
        }
        std::cout << "Please enter a whole number between " << min << " and " << max << ".\n";
    }
}

std::vector<int> generateDataset(int size, InputType type) {
    std::vector<int> data(static_cast<std::size_t>(size));

    if (type == InputType::Random) {
        std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<int> distribution(1, size);
        for (int& value : data) {
            value = distribution(generator);
        }
    } else if (type == InputType::Sorted) {
        for (int i = 0; i < size; ++i) {
            data[i] = i + 1;
        }
    } else {
        for (int i = 0; i < size; ++i) {
            data[i] = size - i;
        }
    }
    return data;
}

std::string getComplexity(const Algorithm& algorithm, InputType type) {
    if (!algorithm.quadratic) {
        return "O(n log n)";
    }
    if (type == InputType::Sorted) {
        return "O(n)";
    }
    return "O(n^2)";
}

int main() {
    const std::vector<Algorithm> algorithms = {
        {"Insertion Sort", insertionSort<int>, true},
        {"Merge Sort", mergeSort<int>, false},
        {"Quick Sort", quickSort<int>, false},
        {"Gnome Sort", gnomeSort<int>, true},
    };

    int size = 0;
    std::cout << "Provide a dataset size:\n";
    if (!readNumber(1, MAX_SIZE, size)) {
        return 1;
    }

    int choice = 0;
    std::cout << "\nSelect input type:\n"
              << "  1. Random array\n"
              << "  2. Already sorted\n"
              << "  3. Reverse sorted\n";
    if (!readNumber(1, 3, choice)) {
        return 1;
    }
    const InputType type = static_cast<InputType>(choice);

    if (size > SLOW_SIZE && type != InputType::Sorted) {
        std::cout << "\nNote: the O(n^2) algorithms can take very long for this size.\n";
    }

    const std::vector<int> dataset = generateDataset(size, type);

    std::cout << "\nRunning benchmarks...\n\n"
              << std::left << std::setw(18) << "Algorithm"
              << std::right << std::setw(12) << "Time (ms)"
              << "    Complexity\n"
              << std::string(44, '-') << '\n';

    bool allSorted = true;
    for (const Algorithm& algorithm : algorithms) {
        const BenchmarkResult result = runBenchmark(algorithm.sort, dataset);

        std::cout << std::left << std::setw(18) << algorithm.name
                  << std::right << std::setw(12) << std::fixed << std::setprecision(3)
                  << result.milliseconds
                  << "    " << getComplexity(algorithm, type) << std::endl;

        if (!result.sorted) {
            std::cout << "  -> " << algorithm.name << " did not sort the data correctly!\n";
            allSorted = false;
        }
    }

    if (!allSorted) {
        return 1;
    }
    std::cout << "\nAll algorithms produced correctly sorted output.\n";
    return 0;
}
