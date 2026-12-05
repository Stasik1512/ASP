#include "returns.hpp"
#include <cerrno>
#include <climits>
#include <cstdlib>
#include <cstring>
#include <iostream>

int g_parse_errno = PARSE_ERR_NONE;

namespace {

    constexpr int DECIMAL_BASE = 10;

    // Внутренняя служебная функция строгого разбора строки в int
    bool parse_strict_impl(const char* s, int& result, int& err_code) {
        if (s == nullptr) {
            err_code = PARSE_ERR_NULL;
            return false;
        }
        if (*s == '\0') {
            err_code = PARSE_ERR_INVALID;
            return false;
        }

        char* endptr = nullptr;
        errno = 0;
        long val = std::strtol(s, &endptr, DECIMAL_BASE);

        if (endptr == s || *endptr != '\0') {
            err_code = PARSE_ERR_INVALID;
            return false;
        }
        if (errno == ERANGE || val < INT_MIN || val > INT_MAX) {
            err_code = PARSE_ERR_RANGE;
            return false;
        }

        result = static_cast<int>(val);
        err_code = PARSE_ERR_NONE;
        return true;
    }

    void test_string_all_methods(const char* str) {
        std::cout << "--- Тестовая строка: " << (str ? std::string("\"") + str + "\"" : "nullptr") << " ---\n";

        // 1. Код ошибки + выходной указатель
        int out_val = -999; // маркер, что значение не должно измениться при ошибке
        if (parse_int(str, &out_val) == 0) {
            std::cout << "  1) parse_int:        Успех -> out = " << out_val << "\n";
        }
        else {
            std::cout << "  1) parse_int:        Ошибка (возврат -1), out не изменён (" << out_val << ")\n";
        }

        // 2. Структура ParseResult
        ParseResult res = parse_int_struct(str);
        if (res.ok == 1) {
            std::cout << "  2) parse_int_struct: Успех -> value = " << res.value << "\n";
        }
        else {
            std::cout << "  2) parse_int_struct: Ошибка (ok = 0)\n";
        }

        // 3. Стиль errno
        int val_errno = parse_int_errno(str);
        if (g_parse_errno == PARSE_ERR_NONE) {
            std::cout << "  3) parse_int_errno:  Успех -> value = " << val_errno << "\n";
        }
        else {
            std::cout << "  3) parse_int_errno:  Ошибка (g_parse_errno = " << g_parse_errno
                << ", возврат = " << val_errno << ")\n";
        }

        // 4. Динамическая память
        int* dyn_ptr = parse_int_alloc(str);
        if (dyn_ptr != nullptr) {
            std::cout << "  4) parse_int_alloc:  Успех -> *ptr = " << *dyn_ptr << " (освобождаем delete)\n";
            delete dyn_ptr;
        }
        else {
            std::cout << "  4) parse_int_alloc:  Ошибка (возврат nullptr)\n";
        }
    }

} // namespace

int parse_int(const char* s, int* out) {
    if (s == nullptr || out == nullptr) {
        return -1;
    }
    int parsed = 0;
    int err = 0;
    if (!parse_strict_impl(s, parsed, err)) {
        return -1;
    }
    *out = parsed;
    return 0;
}

ParseResult parse_int_struct(const char* s) {
    int parsed = 0;
    int err = 0;
    if (!parse_strict_impl(s, parsed, err)) {
        return ParseResult{ 0, 0 };
    }
    return ParseResult{ 1, parsed };
}

int parse_int_errno(const char* s) {
    int parsed = 0;
    int err = 0;
    if (!parse_strict_impl(s, parsed, err)) {
        g_parse_errno = err;
        return 0;
    }
    g_parse_errno = PARSE_ERR_NONE;
    return parsed;
}

int* parse_int_alloc(const char* s) {
    int parsed = 0;
    int err = 0;
    if (!parse_strict_impl(s, parsed, err)) {
        return nullptr;
    }
    return new int(parsed);
}

void run_returns_demo() {
    std::cout << "\n=== РАЗДЕЛ 2 и 5: Возврат значений и проверка контрактов ===\n";
    test_string_all_methods("2026");
    test_string_all_methods("12abc");
    test_string_all_methods("abc");
    test_string_all_methods(nullptr); // Демонстрация нарушения предусловия (NULL)
}
