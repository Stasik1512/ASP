#include "array_io.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>

namespace analyzer {

    std::vector<int> io_generate_random(std::size_t n, int min_val, int max_val) {
        if (n == 0 || n > MAX_ARRAY_SIZE || min_val > max_val) {
            return {};
        }

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(min_val, max_val);

        std::vector<int> arr;
        arr.reserve(n);
        for (std::size_t i = 0; i < n; ++i) {
            arr.push_back(dist(gen));
        }
        return arr;
    }

    std::vector<int> io_read_from_file(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return {};
        }

        std::vector<int> arr;
        int value = 0;
        while (file >> value) {
            if (arr.size() >= MAX_ARRAY_SIZE) {
                break;
            }
            arr.push_back(value);
        }
        return arr;
    }

    void io_print_array(const std::vector<int>& arr) {
        if (arr.empty()) {
            std::cout << "Массив пуст.\n";
            return;
        }

        std::cout << "Массив (" << arr.size() << " эл.): [";
        const std::size_t limit = (arr.size() > PREVIEW_LIMIT) ? PREVIEW_LIMIT : arr.size();

        for (std::size_t i = 0; i < limit; ++i) {
            std::cout << arr[i] << (i + 1 < limit ? ", " : "");
        }
        if (arr.size() > PREVIEW_LIMIT) {
            std::cout << ", ... (показаны первые " << PREVIEW_LIMIT << ")";
        }
        std::cout << "]\n";
    }

    bool io_save_report(const std::string& filename, const StatsResult& res, double median) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        file << std::fixed << std::setprecision(4);
        file << "=== Отчёт статистического анализатора ===\n"
            << "Сумма:                       " << res.sum << "\n"
            << "Среднее арифметическое:      " << res.mean << "\n"
            << "Минимум:                     " << res.min << "\n"
            << "Максимум:                    " << res.max << "\n"
            << "Медиана:                     " << median << "\n"
            << "Дисперсия:                   " << res.variance << "\n"
            << "Среднеквадратичное откл.:    " << res.stddev << "\n"
            << "=========================================\n";

        return file.good();
    }

} // namespace analyzer
