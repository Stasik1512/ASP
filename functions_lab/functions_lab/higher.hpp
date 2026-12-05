#ifndef HIGHER_HPP
#define HIGHER_HPP

#include <cstddef>

/* Псевдонимы типов указателей на функции */
using UnaryIntOp = int (*)(int);
using IntPredicate = bool (*)(int);
using BinaryIntOp = int (*)(int, int);

/* Применяет функцию f к каждому элементу arr[0..n-1] на месте.
 * Контракт: arr != nullptr, f != nullptr, n > 0. */
void apply(int arr[], std::size_t n, UnaryIntOp f);

/* Функциональный map: записывает f(src[i]) в dst[i].
 * Контракт: src != nullptr, dst != nullptr, f != nullptr. */
void map_array(const int src[], int dst[], std::size_t n, UnaryIntOp f);

/* Функциональный filter: копирует элементы, удовлетворяющие pred, в dst.
 * Контракт: src != nullptr, dst != nullptr, pred != nullptr.
 * Возвращает: количество отфильтрованных элементов. */
std::size_t filter_array(const int src[], int dst[], std::size_t n, IntPredicate pred);

/* Функциональный reduce (свёртка): сворачивает массив в одно значение слева направо.
 * Контракт: arr != nullptr, op != nullptr. */
int reduce_array(const int arr[], std::size_t n, int init_val, BinaryIntOp op);

/* Функция, возвращающая указатель на функцию-операцию по символу '+', '-', '*', '/'.
 * При неизвестном символе возвращает nullptr. */
BinaryIntOp get_operation(char op);

/* Компаратор для std::qsort: сортировка по возрастанию. */
int cmp_asc(const void* a, const void* b);

/* Компаратор для std::qsort: сортировка по убыванию. */
int cmp_desc(const void* a, const void* b);

/* Интерактивный запуск демонстрации раздела 4 */
void run_higher_demo();

#endif // HIGHER_HPP
