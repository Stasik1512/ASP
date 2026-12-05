#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "array_io.hpp"
#include "sort.hpp"
#include "stats.hpp"
#include <clocale>
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

    void setup_russian_console() {
#ifdef _WIN32
        SetConsoleCP(CP_UTF8);
        SetConsoleOutputCP(CP_UTF8);
#endif
        std::setlocale(LC_ALL, "ru_RU.UTF-8");
        try {
            std::locale::global(std::locale(""));
            std::cout.imbue(std::locale());
            std::cin.imbue(std::locale());
        }
        catch (const std::runtime_error&) {
            // Оставляем стандартную локаль, если системная недоступна
        }
    }

    void clear_stdin() {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

    void print_menu() {
        std::cout << "\n--- Статистический анализатор числового массива (C++) ---\n"
            << "1. Сгенерировать случайный массив\n"
            << "2. Загрузить массив из файла\n"
            << "3. Вывести массив на экран\n"
            << "4. Отсортировать массив\n"
            << "5. Вычислить и показать статистики\n"
            << "6. Сохранить результаты в файл\n"
            << "0. Выход\n"
            << "Выбор: ";
    }

    void print_stats_console(const analyzer::StatsResult& res, double median) {
        std::cout << std::fixed << std::setprecision(4);
        std::cout << "\n=== Результаты расчётов ===\n"
            << "Сумма:                       " << res.sum << "\n"
            << "Среднее арифметическое:      " << res.mean << "\n"
            << "Минимум:                     " << res.min << "\n"
            << "Максимум:                    " << res.max << "\n"
            << "Медиана:                     " << median << "\n"
            << "Дисперсия:                   " << res.variance << "\n"
            << "Среднеквадратичное откл.:    " << res.stddev << "\n"
            << "===========================\n";
    }

} // namespace

int main() {
    setup_russian_console();

    using namespace analyzer;

    std::vector<int> arr;
    StatsResult res{};
    double median = 0.0;
    bool has_stats = false;
    int choice = -1;

    while (choice != 0) {
        print_menu();
        if (!(std::cin >> choice)) {
            std::cout << "Ошибка: введите номер пункта меню.\n";
            clear_stdin();
            continue;
        }
        clear_stdin();

        switch (choice) {
        case 1: {
            std::size_t n = 0;
            std::cout << "Введите размер массива (1.." << MAX_ARRAY_SIZE << "): ";
            if (!(std::cin >> n) || n == 0 || n > MAX_ARRAY_SIZE) {
                std::cout << "Некорректный размер.\n";
                clear_stdin();
                break;
            }
            clear_stdin();

            arr = io_generate_random(n, DEFAULT_MIN_VAL, DEFAULT_MAX_VAL);
            has_stats = false;
            std::cout << "Сгенерирован массив из " << arr.size() << " элементов.\n";
            break;
        }
        case 2: {
            std::string filename;
            std::cout << "Введите путь к файлу: ";
            std::getline(std::cin, filename);

            auto loaded = io_read_from_file(filename);
            if (!loaded.empty()) {
                arr = std::move(loaded);
                has_stats = false;
                std::cout << "Загружено " << arr.size() << " чисел из '" << filename << "'.\n";
            }
            else {
                std::cout << "Ошибка чтения файла или файл пуст: '" << filename << "'.\n";
            }
            break;
        }
        case 3:
            io_print_array(arr);
            break;
        case 4:
            if (arr.empty()) {
                std::cout << "Сначала загрузите или сгенерируйте массив.\n";
            }
            else {
                sort_array(arr);
                std::cout << "Массив отсортирован.\n";
            }
            break;
        case 5:
            if (arr.empty()) {
                std::cout << "Массив не задан.\n";
            }
            else if (stats_compute(arr, res)) {
                median = stats_median(arr);
                has_stats = true;
                print_stats_console(res, median);
            }
            break;
        case 6: {
            if (arr.empty()) {
                std::cout << "Нет данных для анализа.\n";
                break;
            }
            if (!has_stats && stats_compute(arr, res)) {
                median = stats_median(arr);
                has_stats = true;
            }
            std::string filename;
            std::cout << "Введите имя файла для сохранения отчёта: ";
            std::getline(std::cin, filename);

            if (io_save_report(filename, res, median)) {
                std::cout << "Отчёт сохранён в '" << filename << "'.\n";
            }
            else {
                std::cout << "Ошибка записи в файл '" << filename << "'.\n";
            }
            break;
        }
        case 0:
            std::cout << "Выход из программы.\n";
            break;
        default:
            std::cout << "Неверный пункт меню.\n";
            break;
        }
    }

    return 0;
}
