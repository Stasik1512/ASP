#include "purity.hpp"
#include <iostream>
#include <unordered_map>

namespace {

    constexpr int TEST_ARG = 7;
    constexpr int REPEAT_CALLS = 3;
    int g_impure_counter = 0;

} // namespace

int pure_square(int x) {
    return x * x;
}

int impure_square_with_counter(int x) {
    ++g_impure_counter;
    return x * x;
}

int get_impure_call_count() {
    return g_impure_counter;
}

void reset_impure_call_count() {
    g_impure_counter = 0;
}

void run_purity_demo() {
    std::cout << "\n=== РАЗДЕЛ 3: Чистые функции и побочные эффекты ===\n";
    reset_impure_call_count();

    std::cout << "1) Многократный вызов pure_square(" << TEST_ARG << "):\n";
    for (int i = 1; i <= REPEAT_CALLS; ++i) {
        std::cout << "   Вызов " << i << ": результат = " << pure_square(TEST_ARG)
            << " (состояние программы не изменилось)\n";
    }

    std::cout << "\n2) Многократный вызов impure_square_with_counter(" << TEST_ARG << "):\n";
    for (int i = 1; i <= REPEAT_CALLS; ++i) {
        int r = impure_square_with_counter(TEST_ARG);
        std::cout << "   Вызов " << i << ": результат = " << r
            << ", глобальный счётчик вызовов = " << get_impure_call_count() << "\n";
    }

    std::cout << "\n3) Демонстрация мемоизации (кэширования) для чистой функции:\n";
    std::unordered_map<int, int> cache;
    auto cached_square = [&cache](int x) {
        auto it = cache.find(x);
        if (it != cache.end()) {
            std::cout << "   [КЭШ] Значение для x=" << x << " взято из кэша без вычислений: ";
            return it->second;
        }
        std::cout << "   [ВЫЧИСЛЕНИЕ] Первый вызов pure_square(" << x << "): ";
        int res = pure_square(x);
        cache[x] = res;
        return res;
        };

    std::cout << cached_square(TEST_ARG) << "\n";
    std::cout << cached_square(TEST_ARG) << "\n";
    std::cout << "Вывод: заменять impure-функцию кэшем нельзя, т.к. потеряется инкремент счётчика.\n";
}
