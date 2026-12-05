#include "funcptr.hpp"
#include <iostream>
#include <limits>
#include <utility>

namespace {

    constexpr std::size_t SAMPLE_SIZE = 6;
    constexpr std::size_t OPS_COUNT = 3;

    // Функции для передачи в apply() и массив указателей
    int op_square(int x) { return x * x; }
    int op_negate(int x) { return -x; }
    int op_inc10(int x) { return x + 10; }

    // Функции-компараторы (callbacks)
    bool cmp_ascending(int a, int b) { return a > b; } // по возрастанию (пузырёк меняет, если a > b)
    bool cmp_descending(int a, int b) { return a < b; } // по убыванию

    void print_arr(const int arr[], std::size_t n) {
        std::cout << "[";
        for (std::size_t i = 0; i < n; ++i) {
            std::cout << arr[i] << (i + 1 < n ? ", " : "");
        }
        std::cout << "]\n";
    }

} // namespace

void apply(int arr[], std::size_t n, UnaryIntFunc f) {
    if (arr == nullptr || f == nullptr) {
        return;
    }
    for (std::size_t i = 0; i < n; ++i) {
        arr[i] = f(arr[i]);
    }
}

void sort_with_callback(int arr[], std::size_t n, IntComparator cmp) {
    if (arr == nullptr || cmp == nullptr || n < 2) {
        return;
    }
    for (std::size_t i = 0; i < n - 1; ++i) {
        for (std::size_t j = 0; j < n - i - 1; ++j) {
            if (cmp(arr[j], arr[j + 1])) {
                std::swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void run_funcptr_demo() {
    std::cout << "\n=== РАЗДЕЛ 5: Указатели на функции и Callbacks ===\n";

    int data[SAMPLE_SIZE] = { 5, -2, 8, 1, -7, 4 };
    std::cout << "Исходный массив: ";
    print_arr(data, SAMPLE_SIZE);

    // 1. Массив указателей на функции (диспетчерская таблица / мини-меню)
    UnaryIntFunc operations[OPS_COUNT] = { op_square, op_negate, op_inc10 };
    const char* op_names[OPS_COUNT] = {
        "Возвести в квадрат (x * x)",
        "Сменить знак (-x)",
        "Прибавить 10 (x + 10)"
    };

    std::cout << "\nВыберите преобразование (через массив указателей на функции):\n";
    for (std::size_t i = 0; i < OPS_COUNT; ++i) {
        std::cout << "  " << (i + 1) << ". " << op_names[i] << "\n";
    }
    std::cout << "Ваш выбор (1.." << OPS_COUNT << "): ";

    std::size_t op_idx = 0;
    if (!(std::cin >> op_idx) || op_idx < 1 || op_idx > OPS_COUNT) {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        std::cout << "Некорректный выбор, применяем операцию #1.\n";
        op_idx = 1;
    }

    // 2. Передача выбранной функции как параметра в процедуру высшего порядка apply()
    apply(data, SAMPLE_SIZE, operations[op_idx - 1]);
    std::cout << "После apply():   ";
    print_arr(data, SAMPLE_SIZE);

    // 3. Демонстрация callback-компараторов при сортировке
    sort_with_callback(data, SAMPLE_SIZE, cmp_ascending);
    std::cout << "Сортировка по возрастанию (callback cmp_ascending):  ";
    print_arr(data, SAMPLE_SIZE);

    sort_with_callback(data, SAMPLE_SIZE, cmp_descending);
    std::cout << "Сортировка по убыванию    (callback cmp_descending): ";
    print_arr(data, SAMPLE_SIZE);
}
