# Sorting Benchmark

C++17 console application that measures and compares the execution time of
four sorting algorithms: Insertion Sort, Merge Sort, Quick Sort and Gnome Sort.

## Requirements

A C++17 compiler (GCC or Clang). No external libraries are needed.

## Compile and run

On macOS, replace `g++` with `clang++`.

```sh
g++ -std=c++17 -O2 main.cpp -o benchmark
./benchmark
```

On Windows, run `.\benchmark.exe` instead.

Enter the number of elements (1 to 10,000,000) and choose random, sorted or
reverse-sorted input. Insertion Sort and Gnome Sort are O(n^2) for random and
reversed input, so anything above about 100,000 elements takes a long time there.

## Tests

The tests run every algorithm with `int`, `double` and `std::string`, with edge
cases (empty, one element, duplicates) and with random arrays. `std::sort` is
only used in the tests, to get a reference result.

```sh
g++ -std=c++17 -O2 tests.cpp -o tests
./tests
```

## Files

| File          | Content                                          |
|---------------|--------------------------------------------------|
| `sorting.h`   | the sorting algorithms (templates)               |
| `benchmark.h` | reusable benchmark function                      |
| `main.cpp`    | menu, dataset generation and result table        |
| `tests.cpp`   | tests for the sorting algorithms                 |

## Sorting algorithms

All algorithms are templates that take a `std::vector<T>&`, so they sort in
place from the caller's point of view and work with any type that has `operator<`.

- **Insertion Sort** takes one element at a time and shifts the larger elements
  before it to the right until it fits. If the input is already sorted, nothing
  has to be shifted, which gives O(n).
- **Merge Sort** splits the array in half, sorts both halves recursively and
  merges them. All merges share one buffer. It is a `std::vector`, so its memory
  is freed automatically. The amount of work hardly depends on the input order.
- **Quick Sort** splits the array around a pivot (Hoare partition) and sorts both
  parts. The pivot is the middle element, so sorted and reversed inputs are split
  evenly and stay at O(n log n). O(n^2) is still possible for specially
  constructed inputs. It only recurses into the smaller part and loops over the
  larger one, so it needs at most O(log n) stack space.
- **Gnome Sort** (voluntary) moves forward while two neighbours are in the right
  order. Otherwise it swaps them and takes a step back. It is similar to
  Insertion Sort but uses swaps, so it is usually slower.

| Algorithm      | Best       | Average    | Worst      | Extra space |
|----------------|------------|------------|------------|-------------|
| Insertion Sort | O(n)       | O(n^2)     | O(n^2)     | O(1)        |
| Merge Sort     | O(n log n) | O(n log n) | O(n log n) | O(n)        |
| Quick Sort     | O(n log n) | O(n log n) | O(n^2)     | O(log n)    |
| Gnome Sort     | O(n)       | O(n^2)     | O(n^2)     | O(1)        |

These count comparisons and moves. Comparing two strings also depends on their length.

The program shows the complexity for the selected input type. For random input
this is the average case.

## Benchmark

`runBenchmark` copies the dataset, starts the timer (`std::chrono::steady_clock`),
sorts the copy and stops the timer. Generating, copying and checking the data with
`std::is_sorted` are not part of the measured time. Every algorithm gets a copy of
the same dataset. Each algorithm runs once, so the times vary a bit between runs.
