#ifndef PURITY_HPP
#define PURITY_HPP

/* Чистая функция: результат зависит только от аргумента x, побочных эффектов нет.
 * Контракт: x * x не переполняет int. */
int pure_square(int x);

/* Функция с побочным эффектом: помимо вычисления квадрата изменяет внутренний
 * счётчик вызовов. Не является детерминированной по побочному состоянию. */
int impure_square_with_counter(int x);

/* Возвращает текущее значение счётчика вызовов impure_square_with_counter. */
int get_impure_call_count();

/* Сбрасывает счётчик вызовов в 0. */
void reset_impure_call_count();

/* Интерактивный запуск демонстрации раздела 3 */
void run_purity_demo();

#endif // PURITY_HPP
