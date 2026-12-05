#include "scope.hpp"
#include <iostream>

namespace {

    constexpr int DEMO_ITERATIONS = 4;

    // Глобальная (в пределах модуля) переменная со статическим временем жизни
    int g_module_state = 100;

} // namespace

void demonstrate_variables() {
    int auto_local = 0;          // Автоматическая память: создаётся заново при каждом вызове
    static int static_local = 0; // Статическая память: инициализируется один раз

    ++auto_local;
    ++static_local;
    g_module_state += 10;

    std::cout << "  auto_local = " << auto_local
        << " | static_local = " << static_local
        << " | global_state = " << g_module_state << "\n";
}

unsigned count_calls() {
    static unsigned call_count = 0;
    ++call_count;
    return call_count;
}

void run_scope_demo() {
    std::cout << "\n=== РАЗДЕЛ 4: Область видимости и время жизни ===\n";
    std::cout << "Вызываем demonstrate_variables() " << DEMO_ITERATIONS << " раза подряд:\n";

    for (int i = 1; i <= DEMO_ITERATIONS; ++i) {
        std::cout << "Вызов #" << count_calls() << ": ";
        demonstrate_variables();
    }
    std::cout << "Вывод: auto_local всегда равна 1 (стек очищается), "
        << "а static_local и global_state сохраняют состояние.\n";
}
