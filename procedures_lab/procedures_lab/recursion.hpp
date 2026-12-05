#ifndef RECURSION_HPP
#define RECURSION_HPP

/* Итеративный факториал. Предусловие: n <= 20 (во избежание переполнения uint64). */
unsigned long long fact_iter(unsigned n);

/* Рекурсивный факториал. Предусловие: n <= 20. */
unsigned long long fact_rec(unsigned n);

/* Наивная рекурсия Фибоначчи (экспоненциальная сложность O(2^n)). */
unsigned long long fib_naive(unsigned n);

/* Рекурсия Фибоначчи с мемоизацией (линейная сложность O(n)). */
unsigned long long fib_memo(unsigned n);

/* Итеративное вычисление чисел Фибоначчи (O(n) по времени, O(1) по памяти). */
unsigned long long fib_iter(unsigned n);

/* Рекурсивный алгоритм Евклида (НОД). */
int gcd_rec(int a, int b);

/* Итеративный алгоритм Евклида (НОД). */
int gcd_iter(int a, int b);

/* Ханойские башни (ветвящаяся рекурсия). Предусловие: n >= 1. */
void hanoi(int n, char from, char to, char aux);

/* Интерактивный запуск сравнений и экспериментов раздела 3 */
void run_recursion_demo();

#endif // RECURSION_HPP
