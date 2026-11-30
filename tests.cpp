#include <algorithm>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "sorting.h"

int failures = 0;

template <typename T>
void check(const std::string& name, void (*sortFunction)(std::vector<T>&),
           std::vector<T> input, const std::vector<T>& expected) {
    sortFunction(input);
    const bool ok = (input == expected);
    std::cout << (ok ? "[ OK ] " : "[FAIL] ") << name << '\n';
    if (!ok) {
        ++failures;
    }
}

// std::sort is only used here, to get a reference result to compare against.
void checkRandom(const std::string& name, void (*sortFunction)(std::vector<int>&)) {
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> sizes(0, 200);
    std::uniform_int_distribution<int> values(-50, 50);  // small range => many duplicates

    bool ok = true;
    for (int run = 0; run < 500; ++run) {
        std::vector<int> data(sizes(generator));
        for (int& value : data) {
            value = values(generator);
        }
        std::vector<int> expected = data;
        std::sort(expected.begin(), expected.end());
        sortFunction(data);
        ok = ok && data == expected;
    }
    std::cout << (ok ? "[ OK ] " : "[FAIL] ") << name << " random arrays\n";
    if (!ok) {
        ++failures;
    }
}

void testAlgorithm(const std::string& name,
                   void (*sortInts)(std::vector<int>&),
                   void (*sortDoubles)(std::vector<double>&),
                   void (*sortStrings)(std::vector<std::string>&)) {
    check<int>(name + " int", sortInts,
               {6, 3, 2, 9, -4, 11, 3}, {-4, 2, 3, 3, 6, 9, 11});
    check<double>(name + " double", sortDoubles,
                  {3.5, -1.25, 2.0, 3.14, 0.0}, {-1.25, 0.0, 2.0, 3.14, 3.5});
    check<std::string>(name + " string", sortStrings,
                       {"pear", "apple", "fig", "", "banana", "app"},
                       {"", "app", "apple", "banana", "fig", "pear"});

    check<int>(name + " empty", sortInts, {}, {});
    check<int>(name + " one element", sortInts, {7}, {7});
    check<int>(name + " all equal", sortInts, {5, 5, 5, 5}, {5, 5, 5, 5});
    check<int>(name + " sorted", sortInts, {1, 2, 3, 4, 5}, {1, 2, 3, 4, 5});
    check<int>(name + " reversed", sortInts, {33, 28, 11, 9, 3}, {3, 9, 11, 28, 33});
    checkRandom(name, sortInts);
}

int main() {
    testAlgorithm("Insertion Sort", insertionSort<int>, insertionSort<double>,
                  insertionSort<std::string>);
    testAlgorithm("Merge Sort", mergeSort<int>, mergeSort<double>, mergeSort<std::string>);
    testAlgorithm("Quick Sort", quickSort<int>, quickSort<double>, quickSort<std::string>);
    testAlgorithm("Gnome Sort", gnomeSort<int>, gnomeSort<double>, gnomeSort<std::string>);

    if (failures > 0) {
        std::cout << '\n' << failures << " test(s) failed.\n";
        return 1;
    }
    std::cout << "\nAll tests passed.\n";
    return 0;
}
