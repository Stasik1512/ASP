#ifndef STATS_HPP
#define STATS_HPP

#include <vector>

namespace analyzer {

    struct StatsResult {
        double    mean = 0.0;
        double    variance = 0.0;
        double    stddev = 0.0;
        int       min = 0;
        int       max = 0;
        long long sum = 0;
    };

    /* Предусловие: !arr.empty(). Возвращает true при успехе, false при пустом массиве. */
    bool stats_compute(const std::vector<int>& arr, StatsResult& out);

    /* Медиана. Предусловие: !arr.empty(). Для чётного размера — среднее двух центральных. */
    double stats_median(const std::vector<int>& arr);

} // namespace analyzer

#endif // STATS_HPP
