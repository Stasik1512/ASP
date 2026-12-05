#ifndef RETURNS_HPP
#define RETURNS_HPP

#include <cstddef>

/* Глобальный код ошибки для демонстрации стиля errno */
extern int g_parse_errno;

constexpr int PARSE_ERR_NONE = 0;
constexpr int PARSE_ERR_NULL = 1;
constexpr int PARSE_ERR_INVALID = 2;
constexpr int PARSE_ERR_RANGE = 3;

/* 1. Возврат кода ошибки + выходной параметр-указатель.
 * Контракт:
 *   Предусловие: s != nullptr, out != nullptr.
 *   Постусловие: при успехе *out = разобранное число, возврат 0;
 *                при ошибке *out не изменяется, возврат -1. */
int parse_int(const char* s, int* out);

/* Структура результата для варианта 2 */
struct ParseResult {
    int ok;    // 1 — успех, 0 — ошибка
    int value; // валидно только при ok == 1
};

/* 2. Возврат структуры-результата.
 * Контракт:
 *   Предусловие: s != nullptr.
 *   Постусловие: при успехе ok == 1 и value содержит число; при ошибке ok == 0. */
ParseResult parse_int_struct(const char* s);

/* 3. Стиль errno: возвращает разобранное число, код ошибки пишет в g_parse_errno.
 * Контракт:
 *   Предусловие: s != nullptr.
 *   Постусловие: перед разбором g_parse_errno = PARSE_ERR_NONE;
 *                при ошибке возврат 0 и g_parse_errno != PARSE_ERR_NONE. */
int parse_int_errno(const char* s);

/* 4. Возврат указателя на динамически выделенную память (new int).
 * Контракт:
 *   Предусловие: s != nullptr.
 *   Постусловие: при успехе возвращает валидный указатель (вызывающий обязан вызвать delete);
 *                при ошибке возвращает nullptr. */
int* parse_int_alloc(const char* s);

/* Интерактивный запуск демонстраций разделов 2 и 5 (контракты) */
void run_returns_demo();

#endif // RETURNS_HPP
