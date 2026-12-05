#ifndef FUNCPTR_HPP
#define FUNCPTR_HPP

#include <cstddef>

/* Псевдоним типа указателя на унарную функцию преобразования int -> int */
using UnaryIntFunc = int (*)(int);

/* Псевдоним типа функции-компаратора для сортировки */
using IntComparator = bool (*)(int a, int b);

/* Применяет функцию f к каждому элементу массива arr размером n.
 * Предусловие: arr != nullptr, f != nullptr. */
void apply(int arr[], std::size_t n, UnaryIntFunc f);

/* Сортировка массива с пользовательским компаратором (callback).
 * Предусловие: arr != nullptr, cmp != nullptr. */
void sort_with_callback(int arr[], std::size_t n, IntComparator cmp);

/* Интерактивный запуск демонстрации раздела 5 (включая мини-меню на массиве указателей) */
void run_funcptr_demo();

#endif // FUNCPTR_HPP
