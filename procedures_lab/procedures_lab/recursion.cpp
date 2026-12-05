#include "recursion.hpp"
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

namespace {

    constexpr unsigned FACT_TEST_N = 15;
    constexpr unsigned FIB_TEST_N = 35;
    constexpr unsigned MAX_MEMO_N = 93;
    constexpr int      GCD_A = 1071;
    constexpr int      GCD_B = 462;
    constexpr int      HANOI_DISKS = 3;

    // Счётчики рекурсивных вызовов для экспериментального сравнения
    unsigned long long g_call_counter = 0;

    unsigned long long fib_memo_helper(unsigned n, std::vector<long long>& memo) {
        ++g_call_counter;
        if (n <= 1) {
            return n;
        }
        if (memo[n] != -1) {
            return static_cast<unsigned long long>(memo[n]);
        }
        memo[n] = static_cast<long long>(fib_memo_helper(n - 1, memo) + fib_memo_helper(n - 2, memo));
        return static_cast<unsigned long long>(memo[n]);
    }

    // Бесконечная рекурсия без базового случая для Эксперимента 4
    [[noreturn]] void infinite_recursion(unsigned depth) {
        volatile char stack_frame_padding[1024];
        stack_frame_padding[0] = static_cast<char>(depth & 0xFF);
        if (depth % 500 == 0) {
            std::cout << "Глубина стека: " << depth << " кадров...\n";
        }
        infinite_recursion(depth + 1);
    }

} // namespace

unsigned long long fact_iter(unsigned n) {
    unsigned long long res = 1;
    for (unsigned i = 2; i <= n; ++i) {
        res *= i;
    }
    return res;
}

unsigned long long fact_rec(unsigned n) {
    ++g_call_counter;
    if (n <= 1) {
        return 1;
    }
    return n * fact_rec(n - 1);
}

unsigned long long fib_naive(unsigned n) {
    ++g_call_counter;
    if (n <= 1) {
        return n;
    }
    return fib_naive(n - 1) + fib_naive(n - 2);
}

unsigned long long fib_memo(unsigned n) {
    if (n > MAX_MEMO_N) {
        return 0;
    }
    std::vector<long long> memo(n + 1, -1);
    return fib_memo_helper(n, memo);
}

unsigned long long fib_iter(unsigned n) {
    if (n <= 1) {
        return n;
    }
    unsigned long long prev2 = 0;
    unsigned long long prev1 = 1;
    for (unsigned i = 2; i <= n; ++i) {
        unsigned long long curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

int gcd_rec(int a, int b) {
    ++g_call_counter;
    a = std::abs(a);
    b = std::abs(b);
    if (b == 0) {
        return a;
    }
    return gcd_rec(b, a % b);
}

int gcd_iter(int a, int b) {
    a = std::abs(a);
    b = std::abs(b);
    while (b != 0) {
        int tmp = b;
        b = a % b;
        a = tmp;
    }
    return a;
}

void hanoi(int n, char from, char to, char aux) {
    ++g_call_counter;
    if (n <= 0) {
        return;
    }
    if (n == 1) {
        std::cout << "  Переместить диск 1: " << from << " -> " << to << "\n";
        return;
    }
    hanoi(n - 1, from, aux, to);
    std::cout << "  Переместить диск " << n << ": " << from << " -> " << to << "\n";
    hanoi(n - 1, aux, to, from);
}

void run_recursion_demo() {
    using Clock = std::chrono::high_resolution_clock;

    std::cout << "\n=== РАЗДЕЛ 3: Рекурсия и итерация ===\n";

    // 1. Факториал
    g_call_counter = 0;
    unsigned long long f_r = fact_rec(FACT_TEST_N);
    unsigned long long f_calls = g_call_counter;
    unsigned long long f_i = fact_iter(FACT_TEST_N);
    std::cout << "1) Факториал(" << FACT_TEST_N << "): рекурсивно = " << f_r
        << " (вызовов: " << f_calls << "), итеративно = " << f_i << "\n\n";

    // 2. Числа Фибоначчи (Эксперимент 3)
    std::cout << "2) Числа Фибоначчи для N = " << FIB_TEST_N << ":\n";

    g_call_counter = 0;
    auto t1 = Clock::now();
    unsigned long long res_naive = fib_naive(FIB_TEST_N);
    auto t2 = Clock::now();
    auto us_naive = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1).count();
    unsigned long long calls_naive = g_call_counter;

    g_call_counter = 0;
    auto t3 = Clock::now();
    unsigned long long res_memo = fib_memo(FIB_TEST_N);
    auto t4 = Clock::now();
    auto us_memo = std::chrono::duration_cast<std::chrono::microseconds>(t4 - t3).count();
    unsigned long long calls_memo = g_call_counter;

    auto t5 = Clock::now();
    unsigned long long res_iter = fib_iter(FIB_TEST_N);
    auto t6 = Clock::now();
    auto us_iter = std::chrono::duration_cast<std::chrono::microseconds>(t6 - t5).count();

    std::cout << std::left
        << "   Метод              | Результат | Вызовов       | Время (мкс)\n"
        << "   -------------------+-----------+---------------+------------\n"
        << "   Наивная рекурсия   | " << std::setw(9) << res_naive << " | "
        << std::setw(13) << calls_naive << " | " << us_naive << "\n"
        << "   С мемоизацией      | " << std::setw(9) << res_memo << " | "
        << std::setw(13) << calls_memo << " | " << us_memo << "\n"
        << "   Итеративно         | " << std::setw(9) << res_iter << " | "
        << std::setw(13) << 1 << " | " << us_iter << "\n\n";

    // 3. НОД
    g_call_counter = 0;
    int g_r = gcd_rec(GCD_A, GCD_B);
    std::cout << "3) НОД(" << GCD_A << ", " << GCD_B << "): рекурсивно = " << g_r
        << " (вызовов: " << g_call_counter << "), итеративно = "
        << gcd_iter(GCD_A, GCD_B) << "\n\n";

    // 4. Ханойские башни
    std::cout << "4) Ханойские башни (" << HANOI_DISKS << " диска):\n";
    g_call_counter = 0;
    hanoi(HANOI_DISKS, 'A', 'C', 'B');
    std::cout << "   Всего рекурсивных вызовов: " << g_call_counter << "\n\n";

    // 5. Опциональный тест переполнения стека (Эксперимент 4)
    std::cout << "Запустить тест переполнения стека (вызовет аварийное завершение)? [1 - Да, 0 - Нет]: ";
    int crash_choice = 0;
    if (std::cin >> crash_choice && crash_choice == 1) {
        std::cout << "Запуск бесконечной рекурсии...\n";
        infinite_recursion(1);
    }
}
