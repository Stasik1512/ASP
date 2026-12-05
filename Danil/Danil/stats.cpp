#include "stats.hpp"
#include "sort.hpp"
#include <cmath>
#include <cstddef>

namespace analyzer {

    bool stats_compute(const std::vector<int>& arr, StatsResult& out) {
        if (arr.empty()) {
            return false;
        }

        long long sum = 0;
        int min_val = arr[0];
        int max_val = arr[0];

        for (int val : arr) {
            sum += val;
            if (val < min_val) min_val = val;
            if (val > max_val) max_val = val;
        }

        const auto n = static_cast<double>(arr.size());
        const double mean = static_cast<double>(sum) / n;
        double sq_diff_sum = 0.0;

        for (int val : arr) {
            const double diff = static_cast<double>(val) - mean;
            sq_diff_sum += diff * diff;
        }

        out.sum = sum;
        out.mean = mean;
        out.min = min_val;
        out.max = max_val;
        out.variance = sq_diff_sum / n;
        out.stddev = std::sqrt(out.variance);

        return true;
    }

    double stats_median(const std::vector<int>& arr) {
        if (arr.empty()) {
            return 0.0;
        }

        // Создаём копию, чтобы не модифицировать исходный массив
        std::vector<int> copy = arr;
        sort_array(copy);

        const std::size_t n = copy.size();
        if (n % 2 == 1) {
            return static_cast<double>(copy[n / 2]);
        }
        return (static_cast<double>(copy[n / 2 - 1]) + static_cast<double>(copy[n / 2])) / 2.0;
    }

} // namespace analyzer
