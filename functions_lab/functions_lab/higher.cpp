#include "higher.hpp"
#include <cstdlib>
#include <iostream>

namespace {

    constexpr std::size_t ARR_SIZE = 6;
    constexpr int         CALC_A = 12;
    constexpr int         CALC_B = 4;

    // Унарные функции и предикаты
    int fn_square(int x) { return x * x; }
    int fn_abs(int x) { return (x < 0) ? -x : x; }
    int fn_increment(int x) { return x + 1; }
    bool pred_is_even(int x) { return (x % 2) == 0; }

    // Бинарные операции для reduce и get_operation
    int op_add(int a, int b) { return a + b; }
    int op_sub(int a, int b) { return a - b; }
    int op_mul(int a, int b) { return a * b; }
    int op_div(int a, int b) { return (b != 0) ? (a / b) : 0; }

    void print_arr(const int arr[], std::size_t n) {
        std::cout << "[";
        for (std::size_t i = 0; i < n; ++i) {
            std::cout << arr[i] << (i + 1 < n ? ", " : "");
        }
        std::cout << "]\n";
    }

} // namespace

void apply(int arr[], std::size_t n, UnaryIntOp f) {
    if (arr == nullptr || f == nullptr || n == 0) {
        return;
    }
    for (std::size_t i = 0; i < n; ++i) {
        arr[i] = f(arr[i]);
    }
}

void map_array(const int src[], int dst[], std::size_t n, UnaryIntOp f) {
    if (src == nullptr || dst == nullptr || f == nullptr) {
        return;
    }
    for (std::size_t i = 0; i < n; ++i) {
        dst[i] = f(src[i]);
    }
}

std::size_t filter_array(const int src[], int dst[], std::size_t n, IntPredicate pred) {
    if (src == nullptr || dst == nullptr || pred == nullptr) {
        return 0;
    }
    std::size_t count = 0;
    for (std::size_t i = 0; i < n; ++i) {
        if (pred(src[i])) {
            dst[count++] = src[i];
        }
    }
    return count;
}

int reduce_array(const int arr[], std::size_t n, int init_val, BinaryIntOp op) {
    if (arr == nullptr || op == nullptr) {
        return init_val;
    }
    int acc = init_val;
    for (std::size_t i = 0; i < n; ++i) {
        acc = op(acc, arr[i]);
    }
    return acc;
}

BinaryIntOp get_operation(char op) {
    switch (op) {
    case '+': return op_add;
    case '-': return op_sub;
    case '*': return op_mul;
    case '/': return op_div;
    default:  return nullptr;
    }
}

int cmp_asc(const void* a, const void* b) {
    int arg1 = *static_cast<const int*>(a);
    int arg2 = *static_cast<const int*>(b);
    return (arg1 > arg2) - (arg1 < arg2);
}

int cmp_desc(const void* a, const void* b) {
    int arg1 = *static_cast<const int*>(a);
    int arg2 = *static_cast<const int*>(b);
    return (arg1 < arg2) - (arg1 > arg2);
}

void run_higher_demo() {
    std::cout << "\n=== РАЗДЕЛ 4: Функции высшего порядка и Callbacks ===\n";

    int base[ARR_SIZE] = { -3, 4, -1, 6, 2, -5 };
    std::cout << "Исходный массив: ";
    print_arr(base, ARR_SIZE);

    // 1. Демонстрация apply с разными функциями
    int work[ARR_SIZE];
    for (std::size_t i = 0; i < ARR_SIZE; ++i) work[i] = base[i];
    apply(work, ARR_SIZE, fn_abs);
    std::cout << "1) apply(..., fn_abs):       ";
    print_arr(work, ARR_SIZE);

    apply(work, ARR_SIZE, fn_square);
    std::cout << "   apply(..., fn_square):    ";
    print_arr(work, ARR_SIZE);

    apply(work, ARR_SIZE, fn_increment);
    std::cout << "   apply(..., fn_increment): ";
    print_arr(work, ARR_SIZE);

    // 2. map, filter, reduce
    int mapped[ARR_SIZE];
    map_array(base, mapped, ARR_SIZE, fn_square);
    std::cout << "\n2) map_array (квадраты):     ";
    print_arr(mapped, ARR_SIZE);

    int filtered[ARR_SIZE];
    std::size_t even_count = filter_array(base, filtered, ARR_SIZE, pred_is_even);
    std::cout << "   filter_array (чётные):    ";
    print_arr(filtered, even_count);

    int sum = reduce_array(base, ARR_SIZE, 0, op_add);
    std::cout << "   reduce_array (сумма):     " << sum << "\n";

    // 3. Возврат указателя на функцию: get_operation('*')
    char ops[] = { '+', '-', '*', '/', '?' };
    std::cout << "\n3) Возврат функции через get_operation(op) для " << CALC_A << " и " << CALC_B << ":\n";
    for (char ch : ops) {
        BinaryIntOp fn = get_operation(ch);
        if (fn != nullptr) {
            std::cout << "   get_operation('" << ch << "') -> " << CALC_A << " " << ch << " "
                << CALC_B << " = " << fn(CALC_A, CALC_B) << "\n";
        }
        else {
            std::cout << "   get_operation('" << ch << "') -> nullptr (неизвестная операция)\n";
        }
    }

    // 4. Callback в std::qsort
    std::qsort(base, ARR_SIZE, sizeof(int), cmp_asc);
    std::cout << "\n4) std::qsort с callback cmp_asc:  ";
    print_arr(base, ARR_SIZE);

    std::qsort(base, ARR_SIZE, sizeof(int), cmp_desc);
    std::cout << "   std::qsort с callback cmp_desc: ";
    print_arr(base, ARR_SIZE);
}
