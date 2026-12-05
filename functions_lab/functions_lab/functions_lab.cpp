#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "basics.hpp"
#include "higher.hpp"
#include "purity.hpp"
#include "returns.hpp"
#include <clocale>
#include <iostream>
#include <limits>
#include <locale>
#include <stdexcept>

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
        }
    }

    void clear_stdin() {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

    void print_menu() {
        std::cout << "\n=============================================\n"
            << "        ЛАБОРАТОРИЯ ФУНКЦИЙ (C++17)          \n"
            << "=============================================\n"
            << "1. Объявление, определение и сигнатура\n"
            << "2. Возврат значений и проверка контрактов\n"
            << "3. Чистые функции и побочные эффекты\n"
            << "4. Функции высшего порядка (map/filter/reduce/qsort)\n"
            << "0. Выход\n"
            << "Выберите раздел: ";
    }

} // namespace

int main() {
    setup_russian_console();

    int choice = -1;
    while (choice != 0) {
        print_menu();
        if (!(std::cin >> choice)) {
            std::cout << "Ошибка ввода. Введите число от 0 до 4.\n";
            clear_stdin();
            continue;
        }
        clear_stdin();

        switch (choice) {
        case 1:
            run_basics_demo();
            break;
        case 2:
            run_returns_demo();
            break;
        case 3:
            run_purity_demo();
            break;
        case 4:
            run_higher_demo();
            break;
        case 0:
            std::cout << "Выход из программы.\n";
            break;
        default:
            std::cout << "Неизвестный пункт меню.\n";
            break;
        }
    }

    return 0;
}
