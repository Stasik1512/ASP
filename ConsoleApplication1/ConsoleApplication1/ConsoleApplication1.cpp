#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "BankAccount.hpp"
#include "Car.hpp"
#include "StudentGroup.hpp"
#include <clocale>
#include <exception>
#include <iostream>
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
} // namespace

int main() {
    setup_russian_console();

    try {
        run_task1_tests();
        run_task2_demo();
        run_task3_tests();
        std::cout << "\nВсе задания и тесты выполнены успешно!\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Критическая ошибка: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
