#ifndef SORTING_H
#define SORTING_H

#include <cstddef>
#include <utility>
#include <vector>

// All functions sort in ascending order and only need operator< on T.

// ---------- Insertion Sort ----------

template <typename T>
void insertionSort(std::vector<T>& arr) {
    for (std::size_t i = 1; i < arr.size(); ++i) {
        T current = std::move(arr[i]);
        std::size_t j = i;
        while (j > 0 && current < arr[j - 1]) {
            arr[j] = std::move(arr[j - 1]);
            --j;
        }
        arr[j] = std::move(current);
    }
}

// ---------- Merge Sort ----------

// Merges the sorted ranges [left, mid) and [mid, right).
template <typename T>
void merge(std::vector<T>& arr, std::vector<T>& buffer,
           std::size_t left, std::size_t mid, std::size_t right) {
    std::size_t i = left;
    std::size_t j = mid;

    for (std::size_t k = left; k < right; ++k) {
        // take from the right half only if it is strictly smaller (keeps it stable)
        if (i < mid && (j >= right || !(arr[j] < arr[i]))) {
            buffer[k] = std::move(arr[i++]);
        } else {
            buffer[k] = std::move(arr[j++]);
        }
    }

    for (std::size_t k = left; k < right; ++k) {
        arr[k] = std::move(buffer[k]);
    }
}

template <typename T>
void mergeSortRange(std::vector<T>& arr, std::vector<T>& buffer,
                    std::size_t left, std::size_t right) {
    if (right - left < 2) {
        return;
    }
    const std::size_t mid = left + (right - left) / 2;
    mergeSortRange(arr, buffer, left, mid);
    mergeSortRange(arr, buffer, mid, right);
    merge(arr, buffer, left, mid, right);
}

template <typename T>
void mergeSort(std::vector<T>& arr) {
    // one buffer for all merges, freed automatically by std::vector
    std::vector<T> buffer(arr.size());
    mergeSortRange(arr, buffer, 0, arr.size());
}

// ---------- Quick Sort ----------

// Hoare partition. The middle element is the pivot, so sorted and
// reverse-sorted inputs are split evenly instead of hitting O(n^2).
// Returns p such that everything in [low, p] <= everything in [p + 1, high].
template <typename T>
std::size_t partition(std::vector<T>& arr, std::size_t low, std::size_t high) {
    const T pivot = arr[low + (high - low) / 2];
    std::size_t i = low;
    std::size_t j = high;

    while (true) {
        while (arr[i] < pivot) {
            ++i;
        }
        while (pivot < arr[j]) {
            --j;
        }
        if (i >= j) {
            return j;
        }
        std::swap(arr[i], arr[j]);
        ++i;
        --j;
    }
}

template <typename T>
void quickSortRange(std::vector<T>& arr, std::size_t low, std::size_t high) {
    while (low < high) {
        const std::size_t p = partition(arr, low, high);

        // recurse into the smaller part and loop over the larger one,
        // so the recursion depth is at most O(log n)
        if (p - low < high - (p + 1)) {
            quickSortRange(arr, low, p);
            low = p + 1;
        } else {
            quickSortRange(arr, p + 1, high);
            high = p;
        }
    }
}

template <typename T>
void quickSort(std::vector<T>& arr) {
    if (arr.size() > 1) {
        quickSortRange(arr, 0, arr.size() - 1);
    }
}

// ---------- Gnome Sort (voluntary) ----------

// Walks forward while the order is right, otherwise swaps and steps back.
template <typename T>
void gnomeSort(std::vector<T>& arr) {
    std::size_t pos = 1;
    while (pos < arr.size()) {
        if (pos == 0 || !(arr[pos] < arr[pos - 1])) {
            ++pos;
        } else {
            std::swap(arr[pos], arr[pos - 1]);
            --pos;
        }
    }
}

#endif
