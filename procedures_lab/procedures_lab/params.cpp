#include "params.hpp"
#include <iostream>

namespace {

    constexpr int MULTIPLIER = 2;
    constexpr int TEST_INIT_VAL = 10;
    constexpr int TEST_DIVIDEND = 29;
    constexpr int TEST_DIVISOR = 5;
    constexpr std::size_t ARR_LEN = 4;

    void print_array_inline(const int arr[], std::size_t n) {
        std::cout << "[";
        for (std::size_t i = 0; i < n; ++i) {
            std::cout << arr[i] << (i + 1 < n ? ", " : "");
        }
        std::cout << "]";
    }

} // namespace

int demo_by_value(int x) {
    x *= MULTIPLIER;
    std::cout << "  [внутри demo_by_value] локальная копия x = " << x << "\n";
    return x;
}

int demo_by_pointer(int* x) {
    if (x == nullptr) {
        return -1;
    }
    *x *= MULTIPLIER;
    std::cout << "  [внутри demo_by_pointer] *x = " << *x << " (адрес: " << x << ")\n";
    return 0;
}

void demo_by_reference(int& x) {
    x *= MULTIPLIER;
    std::cout << "  [внутри demo_by_reference] x = " << x << " (адрес: " << &x << ")\n";
}

int demo_array(int arr[], std::size_t n) {
    if (arr == nullptr || n == 0) {
        return -1;
    }
    // Подавляем предупреждение компилятора о sizeof на параметре-массиве,
    // но намеренно вычисляем его через указатель для демонстрации распада
    const int* ptr_view = arr;
    std::cout << "  [внутри demo_array] sizeof(arr как указателя) = " << sizeof(ptr_view)
        << " байт, sizeof(arr[0]) = " << sizeof(arr[0]) << " байт\n";

    for (std::size_t i = 0; i < n; ++i) {
        arr[i] *= MULTIPLIER;
    }
    return 0;
}

DivResult div_struct(int a, int b) {
    if (b == 0) {
        return DivResult{ 0, 0, -1 };
    }
    return DivResult{ a / b, a % b, 0 };
}

int div_out_params(int a, int b, int* q, int* r) {
    if (b == 0 || q == nullptr || r == nullptr) {
        return -1;
    }
    *q = a / b;
    *r = a % b;
    return 0;
}

int div_out_refs(int a, int b, int& q, int& r) {
    if (b == 0) {
        return -1;
    }
    q = a / b;
    r = a % b;
    return 0;
}

void run_params_demo() {
    std::cout << "\n=== РАЗДЕЛ 1: Способы передачи параметров ===\n";

    int x = TEST_INIT_VAL;
    std::cout << "1) По значению: до вызова x = " << x << "\n";
    demo_by_value(x);
    std::cout << "   После вызова x = " << x << " (НЕ изменилось: работа шла с копией)\n\n";

    std::cout << "2) По указателю: до вызова x = " << x << " (адрес: " << &x << ")\n";
    demo_by_pointer(&x);
    std::cout << "   После вызова x = " << x << " (ИЗМЕНИЛОСЬ через разыменование адреса)\n\n";

    std::cout << "3) По ссылке (C++): до вызова x = " << x << " (адрес: " << &x << ")\n";
    demo_by_reference(x);
    std::cout << "   После вызова x = " << x << " (ИЗМЕНИЛОСЬ напрямую без nullptr)\n\n";

    int arr[ARR_LEN] = { 1, 2, 3, 4 };
    std::cout << "4) Передача массива: в main sizeof(arr) = " << sizeof(arr)
        << " байт (" << ARR_LEN << " * " << sizeof(arr[0]) << ")\n";
    std::cout << "   До вызова: ";
    print_array_inline(arr, ARR_LEN);
    std::cout << "\n";
    demo_array(arr, ARR_LEN);
    std::cout << "   После вызова: ";
    print_array_inline(arr, ARR_LEN);
    std::cout << " (ИЗМЕНИЛСЯ, т.к. массив распался в указатель int*)\n";

    std::cout << "\n=== РАЗДЕЛ 2: Возврат результатов (" << TEST_DIVIDEND
        << " / " << TEST_DIVISOR << ") ===\n";

    DivResult res = div_struct(TEST_DIVIDEND, TEST_DIVISOR);
    std::cout << "1) Через struct return: частное = " << res.quotient
        << ", остаток = " << res.remainder << "\n";

    int q_ptr = 0, r_ptr = 0;
    if (div_out_params(TEST_DIVIDEND, TEST_DIVISOR, &q_ptr, &r_ptr) == 0) {
        std::cout << "2) Через указатели:     частное = " << q_ptr
            << ", остаток = " << r_ptr << "\n";
    }

    int q_ref = 0, r_ref = 0;
    if (div_out_refs(TEST_DIVIDEND, TEST_DIVISOR, q_ref, r_ref) == 0) {
        std::cout << "3) Через ссылки (C++):  частное = " << q_ref
            << ", остаток = " << r_ref << "\n";
    }
}
