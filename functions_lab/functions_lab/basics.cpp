#include "basics.hpp"
#include <iostream>

namespace {
    constexpr int    SAMPLE_INT = -42;
    constexpr double SAMPLE_DOUBLE = -3.1415;
} // namespace

int abs_int(int x) {
    return (x < 0) ? -x : x;
}

double abs_double(double x) {
    return (x < 0.0) ? -x : x;
}

int overloaded_abs(int x) {
    return (x < 0) ? -x : x;
}

double overloaded_abs(double x) {
    return (x < 0.0) ? -x : x;
}

void run_basics_demo() {
    std::cout << "\n=== РАЗДЕЛ 1: Объявление, определение и сигнатура ===\n";
    std::cout << "1) Имитация перегрузки в стиле C (разные имена):\n"
        << "   abs_int(" << SAMPLE_INT << ") = " << abs_int(SAMPLE_INT) << "\n"
        << "   abs_double(" << SAMPLE_DOUBLE << ") = " << abs_double(SAMPLE_DOUBLE) << "\n\n";

    std::cout << "2) Перегрузка функций в C++ (одно имя overloaded_abs, разные типы параметров):\n"
        << "   overloaded_abs(" << SAMPLE_INT << ") [int]    = " << overloaded_abs(SAMPLE_INT) << "\n"
        << "   overloaded_abs(" << SAMPLE_DOUBLE << ") [double] = " << overloaded_abs(SAMPLE_DOUBLE) << "\n\n";

    std::cout << "Пояснение: в языке C отсутствует декорирование имён (name mangling),\n"
        << "поэтому в объектный файл попадает только голое имя функции, что запрещает перегрузку.\n"
        << "В C++ в имя символа кодируются типы параметров (проверьте через `nm -C basics.o`).\n";
}
