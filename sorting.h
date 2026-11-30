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

#endif
