#ifndef ARRAY_IO_HPP
#define ARRAY_IO_HPP

#include "stats.hpp"
#include <cstddef>
#include <string>
#include <vector>

namespace analyzer {

	constexpr std::size_t MAX_ARRAY_SIZE = 1'000'000;
	constexpr int         DEFAULT_MIN_VAL = -100;
	constexpr int         DEFAULT_MAX_VAL = 100;
	constexpr std::size_t PREVIEW_LIMIT = 20;

	/* Генерирует вектор из n случайных целых чисел в диапазоне [min_val, max_val]. */
	std::vector<int> io_generate_random(std::size_t n, int min_val, int max_val);

	/* Читает целые числа из текстового файла. Возвращает пустой вектор при ошибке. */
	std::vector<int> io_read_from_file(const std::string& filename);

	/* Выводит элементы массива в консоль. */
	void io_print_array(const std::vector<int>& arr);

	/* Сохраняет результаты статистического анализа в файл. Возвращает true при успехе. */
	bool io_save_report(const std::string& filename, const StatsResult& res, double median);

} // namespace analyzer

#endif // ARRAY_IO_HPP
