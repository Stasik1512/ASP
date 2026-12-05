#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "funcptr.hpp"
#include "params.hpp"
#include "recursion.hpp"
#include "scope.hpp"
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
            // Оставляем стандартную локаль, если системная не настроена
        }
    }

    void clear_stdin() {
        std::cin.clear();
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }

    void print_main_menu() {
        std::cout << "\n=============================================\n"
            << "       ЛАБОРАТОРИЯ ПРОЦЕДУР (C++17)          \n"
            << "=============================================\n"
            << "1. Передача параметров и возврат результатов\n"
            << "2. Рекурсия, мемоизация и итерация\n"
            << "3. Область видимости и время жизни (static)\n"
            << "4. Указатели на функции и callbacks\n"
            << "0. Выход\n"
            << "Выберите раздел: ";
    }

} // namespace

int main() {
    setup_russian_console();

    int choice = -1;
    while (choice != 0) {
        print_main_menu();
        if (!(std::cin >> choice)) {
            std::cout << "Ошибка ввода. Введите число от 0 до 4.\n";
            clear_stdin();
            continue;
        }
        clear_stdin();

        switch (choice) {
        case 1:
            run_params_demo();
            break;
        case 2:
            run_recursion_demo();
            clear_stdin();
            break;
        case 3:
            run_scope_demo();
            break;
        case 4:
            run_funcptr_demo();
            clear_stdin();
            break;
        case 0:
            std::cout << "Завершение работы.\n";
            break;
        default:
            std::cout << "Неизвестный пункт меню.\n";
            break;
        }
    }

    return 0;
}
