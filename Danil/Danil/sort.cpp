#include "sort.hpp"
#include <cstddef>
#include <utility>

namespace {

    // Внутренние служебные функции скрыты в анонимном пространстве имён (аналог static в C)
    std::size_t partition(std::vector<int>& arr, std::size_t low, std::size_t high) {
        int pivot = arr[high];
        std::size_t i = low;

        for (std::size_t j = low; j < high; ++j) {
            if (arr[j] <= pivot) {
                std::swap(arr[i], arr[j]);
                ++i;
            }
        }
        std::swap(arr[i], arr[high]);
        return i;
    }

    void quicksort_impl(std::vector<int>& arr, std::size_t low, std::size_t high) {
        if (low < high) {
            std::size_t p = partition(arr, low, high);
            if (p > 0) {
                quicksort_impl(arr, low, p - 1);
            }
            quicksort_impl(arr, p + 1, high);
        }
    }

} // namespace

namespace analyzer {

    void sort_array(std::vector<int>& arr) {
        if (arr.size() < 2) {
            return;
        }
        quicksort_impl(arr, 0, arr.size() - 1);
    }

} // namespace analyzer
