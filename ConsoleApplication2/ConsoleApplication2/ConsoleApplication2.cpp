#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <windows.h>
#endif

#include <algorithm>
#include <cctype>
#include <clocale>
#include <cmath>
#include <cstdio>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

    constexpr const char* DEFAULT_DB_FILE = "expenses.csv";
    constexpr int SECONDS_IN_DAY = 86400;
    constexpr int SECONDS_IN_HOUR = 3600;
    constexpr int SECONDS_IN_MINUTE = 60;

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

    std::string trim(const std::string& s) {
        std::size_t first = 0;
        while (first < s.size() && std::isspace(static_cast<unsigned char>(s[first]))) {
            ++first;
        }
        std::size_t last = s.size();
        while (last > first && std::isspace(static_cast<unsigned char>(s[last - 1]))) {
            --last;
        }
        return s.substr(first, last - first);
    }

    std::time_t timegm_portable(std::tm* tm_utc) {
#ifdef _WIN32
        return _mkgmtime(tm_utc);
#else
        return timegm(tm_utc);
#endif
    }

    std::tm to_local_tm(std::time_t utc_ts) {
        std::tm result{};
#ifdef _WIN32
        localtime_s(&result, &utc_ts);
#else
        localtime_r(&utc_ts, &result);
#endif
        return result;
    }

    std::tm to_utc_tm(std::time_t utc_ts) {
        std::tm result{};
#ifdef _WIN32
        gmtime_s(&result, &utc_ts);
#else
        gmtime_r(&utc_ts, &result);
#endif
        return result;
    }

    long get_local_utc_offset_seconds(std::time_t ref_ts) {
        std::tm local_tm = to_local_tm(ref_ts);
        std::tm utc_tm = to_utc_tm(ref_ts);
        local_tm.tm_isdst = 0;
        utc_tm.tm_isdst = 0;
        std::time_t t_loc = timegm_portable(&local_tm);
        std::time_t t_utc = timegm_portable(&utc_tm);
        return static_cast<long>(std::difftime(t_loc, t_utc));
    }

    std::string format_timezone_offset(std::time_t ref_ts = std::time(nullptr)) {
        long offset_sec = get_local_utc_offset_seconds(ref_ts);
        char sign = (offset_sec >= 0) ? '+' : '-';
        long abs_sec = std::abs(offset_sec);
        long hours = abs_sec / SECONDS_IN_HOUR;
        long minutes = (abs_sec % SECONDS_IN_HOUR) / SECONDS_IN_MINUTE;

        std::ostringstream oss;
        oss << "UTC" << sign << hours;
        if (minutes != 0) {
            oss << ":" << std::setw(2) << std::setfill('0') << minutes;
        }
        return oss.str();
    }

    std::string format_local_datetime(std::time_t utc_ts) {
        std::tm loc = to_local_tm(utc_ts);
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%02d.%02d.%04d %02d:%02d",
            loc.tm_mday, loc.tm_mon + 1, loc.tm_year + 1900,
            loc.tm_hour, loc.tm_min);
        return buf;
    }

    std::string format_utc_iso(std::time_t utc_ts) {
        std::tm u = to_utc_tm(utc_ts);
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%04d-%02d-%02dT%02d:%02d:%02dZ",
            u.tm_year + 1900, u.tm_mon + 1, u.tm_mday,
            u.tm_hour, u.tm_min, u.tm_sec);
        return buf;
    }

    bool parse_utc_iso(const std::string& iso, std::time_t& out_utc) {
        int y = 0, m = 0, d = 0, hh = 0, mm = 0, ss = 0;
        if (std::sscanf(iso.c_str(), "%d-%d-%dT%d:%d:%dZ", &y, &m, &d, &hh, &mm, &ss) != 6) {
            return false;
        }
        std::tm tm_utc{};
        tm_utc.tm_year = y - 1900;
        tm_utc.tm_mon = m - 1;
        tm_utc.tm_mday = d;
        tm_utc.tm_hour = hh;
        tm_utc.tm_min = mm;
        tm_utc.tm_sec = ss;
        out_utc = timegm_portable(&tm_utc);
        return out_utc != static_cast<std::time_t>(-1);
    }

    std::string get_russian_weekday(std::time_t utc_ts) {
        static const char* DAYS[7] = {
            "Воскресенье", "Понедельник", "Вторник", "Среда", "Четверг", "Пятница", "Суббота"
        };
        std::tm loc = to_local_tm(utc_ts);
        if (loc.tm_wday >= 0 && loc.tm_wday < 7) {
            return DAYS[loc.tm_wday];
        }
        return "";
    }

    bool is_valid_calendar_date(int day, int month, int year) {
        if (year < 1970 || year > 2100 || month < 1 || month > 12 || day < 1) {
            return false;
        }
        static const int DAYS_IN_MONTH[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        int max_day = DAYS_IN_MONTH[month - 1];
        bool is_leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (month == 2 && is_leap) {
            max_day = 29;
        }
        return day <= max_day;
    }

    bool parse_local_datetime(const std::string& input, std::time_t& out_utc) {
        int d = 0, m = 0, y = 0, hh = 0, mm = 0;
        char extra = '\0';
        if (std::sscanf(input.c_str(), "%d.%d.%d %d:%d %c", &d, &m, &y, &hh, &mm, &extra) != 5) {
            return false;
        }
        if (!is_valid_calendar_date(d, m, y) || hh < 0 || hh > 23 || mm < 0 || mm > 59) {
            return false;
        }
        std::tm loc{};
        loc.tm_mday = d;
        loc.tm_mon = m - 1;
        loc.tm_year = y - 1900;
        loc.tm_hour = hh;
        loc.tm_min = mm;
        loc.tm_sec = 0;
        loc.tm_isdst = -1;

        out_utc = std::mktime(&loc);
        return out_utc != static_cast<std::time_t>(-1);
    }

    bool parse_local_date_bound(const std::string& input, bool end_of_day, std::time_t& out_utc) {
        int d = 0, m = 0, y = 0;
        char extra = '\0';
        if (std::sscanf(input.c_str(), "%d.%d.%d %c", &d, &m, &y, &extra) != 3) {
            return false;
        }
        if (!is_valid_calendar_date(d, m, y)) {
            return false;
        }
        std::tm loc{};
        loc.tm_mday = d;
        loc.tm_mon = m - 1;
        loc.tm_year = y - 1900;
        loc.tm_hour = end_of_day ? 23 : 0;
        loc.tm_min = end_of_day ? 59 : 0;
        loc.tm_sec = end_of_day ? 59 : 0;
        loc.tm_isdst = -1;

        out_utc = std::mktime(&loc);
        return out_utc != static_cast<std::time_t>(-1);
    }

    bool parse_money_strict(const std::string& raw, double& out_amount, std::string& err_msg) {
        std::string s = trim(raw);
        if (s.empty()) {
            err_msg = "Сумма не может быть пустой.";
            return false;
        }
        if (s[0] == '-') {
            err_msg = "Сумма не может быть отрицательной.";
            return false;
        }
        if (s[0] == '+') {
            err_msg = "Не используйте знак '+' перед числом.";
            return false;
        }

        int sep_count = 0;
        std::size_t sep_pos = std::string::npos;
        bool has_digits = false;

        for (std::size_t i = 0; i < s.size(); ++i) {
            unsigned char ch = static_cast<unsigned char>(s[i]);
            if (std::isdigit(ch)) {
                has_digits = true;
            }
            else if (ch == '.' || ch == ',') {
                ++sep_count;
                sep_pos = i;
                s[i] = '.';
            }
            else {
                err_msg = "Недопустимые символы в сумме (разрешены только цифры и разделитель дробной части).";
                return false;
            }
        }

        if (!has_digits || sep_count > 1 || sep_pos == 0 || sep_pos == s.size() - 1) {
            err_msg = "Некорректный формат числа (пример: 1250,50 или 500).";
            return false;
        }

        if (sep_pos != std::string::npos) {
            std::size_t frac_digits = s.size() - sep_pos - 1;
            if (frac_digits > 2) {
                err_msg = "Допускается не более 2 знаков после запятой.";
                return false;
            }
        }

        try {
            double val = std::stod(s);
            if (val < 0.0 || !std::isfinite(val)) {
                err_msg = "Некорректное значение суммы.";
                return false;
            }
            out_amount = std::round(val * 100.0) / 100.0;
            return true;
        }
        catch (const std::exception&) {
            err_msg = "Число выходит за допустимые пределы.";
            return false;
        }
    }

    std::string format_currency_ru(double amount) {
        long long total_kopecks = std::llround(std::abs(amount) * 100.0);
        long long rubles = total_kopecks / 100;
        long long kopecks = total_kopecks % 100;

        std::string rub_str = std::to_string(rubles);
        std::string grouped;
        int count = 0;
        for (int i = static_cast<int>(rub_str.size()) - 1; i >= 0; --i) {
            if (count > 0 && count % 3 == 0) {
                grouped.push_back(' ');
            }
            grouped.push_back(rub_str[static_cast<std::size_t>(i)]);
            ++count;
        }
        std::reverse(grouped.begin(), grouped.end());

        std::ostringstream oss;
        if (amount < 0.0) {
            oss << "-";
        }
        oss << grouped << "," << std::setw(2) << std::setfill('0') << kopecks << " ₽";
        return oss.str();
    }
    struct Expense {
        double amount = 0.0;
        std::string category;
        std::time_t timestamp_utc = 0;
    };

    using ExpenseList = std::vector<Expense>;
    using StringList = std::vector<std::string>;

    std::string escape_csv(const std::string& field) {
        bool need_quotes = field.find_first_of(";\"\n\r") != std::string::npos;
        if (!need_quotes) {
            return field;
        }
        std::string out = "\"";
        for (char ch : field) {
            if (ch == '"') out += "\"\"";
            else out.push_back(ch);
        }
        out += "\"";
        return out;
    }

    StringList split_csv_line(const std::string& line) {
        StringList fields;
        std::string cur;
        bool in_quotes = false;

        for (std::size_t i = 0; i < line.size(); ++i) {
            char ch = line[i];
            if (in_quotes) {
                if (ch == '"') {
                    if (i + 1 < line.size() && line[i + 1] == '"') {
                        cur.push_back('"');
                        ++i;
                    }
                    else {
                        in_quotes = false;
                    }
                }
                else {
                    cur.push_back(ch);
                }
            }
            else {
                if (ch == '"') {
                    in_quotes = true;
                }
                else if (ch == ';') {
                    fields.push_back(cur);
                    cur.clear();
                }
                else {
                    cur.push_back(ch);
                }
            }
        }
        fields.push_back(cur);
        return fields;
    }

    bool save_expenses_csv(const std::string& filename, const ExpenseList& items) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }
        file << "utc_datetime;amount;category\n";
        file << std::fixed << std::setprecision(2);
        for (const auto& e : items) {
            file << format_utc_iso(e.timestamp_utc) << ";"
                << e.amount << ";"
                << escape_csv(e.category) << "\n";
        }
        return file.good();
    }

    bool load_expenses_csv(const std::string& filename, ExpenseList& out_items, std::size_t& skipped_rows) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }

        ExpenseList loaded;
        skipped_rows = 0;
        std::string line;
        bool is_header = true;

        while (std::getline(file, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.empty()) continue;
            if (is_header) {
                is_header = false;
                if (line.find("utc_datetime") != std::string::npos) {
                    continue;
                }
            }

            StringList cols = split_csv_line(line);
            if (cols.size() != 3) {
                ++skipped_rows;
                continue;
            }

            std::time_t utc_ts = 0;
            double amount = 0.0;
            std::string err;
            std::string cat = trim(cols[2]);

            if (!parse_utc_iso(trim(cols[0]), utc_ts) ||
                !parse_money_strict(cols[1], amount, err) ||
                cat.empty()) {
                ++skipped_rows;
                continue;
            }

            loaded.push_back(Expense{ amount, cat, utc_ts });
        }

        out_items = std::move(loaded);
        return true;
    }

    void print_expenses_table(const ExpenseList& items) {
        if (items.empty()) {
            std::cout << "Список расходов пуст.\n";
            return;
        }

        std::cout << "\nЛокальный часовой пояс: " << format_timezone_offset() << "\n";
        std::cout << "-----------------------------------------------------------------------------\n";
        std::cout << std::left
            << std::setw(4) << "№" << " | "
            << std::setw(18) << "Дата и время" << " | "
            << std::setw(13) << "День недели" << " | "
            << std::setw(18) << "Категория" << " | "
            << "Сумма\n";
        std::cout << "-----------------------------------------------------------------------------\n";

        for (std::size_t i = 0; i < items.size(); ++i) {
            const auto& e = items[i];
            std::cout << std::left
                << std::setw(4) << (i + 1) << " | "
                << std::setw(18) << format_local_datetime(e.timestamp_utc) << " | "
                << std::setw(13) << get_russian_weekday(e.timestamp_utc) << " | "
                << std::setw(18) << e.category.substr(0, 18) << " | "
                << format_currency_ru(e.amount) << "\n";
        }
        std::cout << "-----------------------------------------------------------------------------\n";
    }

    void action_add_expense(ExpenseList& items) {
        std::cout << "\n--- Добавление нового расхода ---\n";

        double amount = 0.0;
        while (true) {
            std::cout << "Введите сумму (например, 1234,50): ";
            std::string raw_amount;
            if (!std::getline(std::cin, raw_amount)) return;

            std::string err;
            if (parse_money_strict(raw_amount, amount, err)) {
                break;
            }
            std::cout << "Ошибка: " << err << " Попробуйте снова.\n";
        }

        std::string category;
        while (true) {
            std::cout << "Введите категорию (например, Продукты, Транспорт): ";
            if (!std::getline(std::cin, category)) return;
            category = trim(category);
            if (!category.empty()) {
                break;
            }
            std::cout << "Ошибка: категория не может быть пустой.\n";
        }

        std::time_t now_utc = std::time(nullptr);
        std::string default_dt = format_local_datetime(now_utc);
        std::time_t chosen_utc = now_utc;

        while (true) {
            std::cout << "Введите дату и время (дд.мм.гггг чч:мм) [" << format_timezone_offset(now_utc)
                << "]\n(нажмите Enter для текущего времени: " << default_dt << "): ";
            std::string raw_dt;
            if (!std::getline(std::cin, raw_dt)) return;
            raw_dt = trim(raw_dt);

            if (raw_dt.empty()) {
                chosen_utc = std::time(nullptr);
                break;
            }

            std::time_t parsed_utc = 0;
            if (!parse_local_datetime(raw_dt, parsed_utc)) {
                std::cout << "Ошибка: неверный формат или несуществующая дата/время.\n";
                continue;
            }
            if (parsed_utc > std::time(nullptr)) {
                std::cout << "Ошибка: дата и время расхода не могут быть позже текущего момента.\n";
                continue;
            }
            chosen_utc = parsed_utc;
            break;
        }

        items.push_back(Expense{ amount, category, chosen_utc });
        std::cout << "Расход добавлен: " << format_currency_ru(amount)
            << " | " << category
            << " | " << format_local_datetime(chosen_utc)
            << " (" << format_timezone_offset(chosen_utc) << ", UTC: "
            << format_utc_iso(chosen_utc) << ")\n";
    }

    bool prompt_date_range(std::time_t& from_utc, std::time_t& to_utc) {
        std::string s_from, s_to;
        std::cout << "Введите начальную дату «с» (дд.мм.гггг): ";
        if (!std::getline(std::cin, s_from) || !parse_local_date_bound(trim(s_from), false, from_utc)) {
            std::cout << "Ошибка: некорректная начальная дата.\n";
            return false;
        }

        std::cout << "Введите конечную дату «по» (дд.мм.гггг): ";
        if (!std::getline(std::cin, s_to) || !parse_local_date_bound(trim(s_to), true, to_utc)) {
            std::cout << "Ошибка: некорректная конечная дата.\n";
            return false;
        }

        if (from_utc > to_utc) {
            std::cout << "Ошибка: дата «с» не может быть позже даты «по».\n";
            return false;
        }
        return true;
    }

    void action_filter_by_date(const ExpenseList& items) {
        std::cout << "\n--- Фильтрация расходов по дате ---\n";
        if (items.empty()) {
            std::cout << "Список расходов пуст.\n";
            return;
        }

        std::time_t from_utc = 0, to_utc = 0;
        if (!prompt_date_range(from_utc, to_utc)) {
            return;
        }

        ExpenseList filtered;
        for (const auto& e : items) {
            if (e.timestamp_utc >= from_utc && e.timestamp_utc <= to_utc) {
                filtered.push_back(e);
            }
        }

        if (filtered.empty()) {
            std::cout << "За выбранный период расходов не найдено.\n";
        }
        else {
            print_expenses_table(filtered);
        }
    }

    void action_summary(const ExpenseList& items) {
        std::cout << "\n--- Сводка расходов за период ---\n";
        if (items.empty()) {
            std::cout << "Список расходов пуст.\n";
            return;
        }

        std::time_t from_utc = 0, to_utc = 0;
        if (!prompt_date_range(from_utc, to_utc)) {
            return;
        }

        double total_sum = 0.0;
        std::size_t count = 0;
        const Expense* max_expense = nullptr;

        for (const auto& e : items) {
            if (e.timestamp_utc >= from_utc && e.timestamp_utc <= to_utc) {
                total_sum += e.amount;
                ++count;
                if (max_expense == nullptr || e.amount > max_expense->amount) {
                    max_expense = &e;
                }
            }
        }

        if (count == 0) {
            std::cout << "За указанный период записей не найдено.\n";
            return;
        }

        long long span_seconds = static_cast<long long>(to_utc - from_utc) + 1;
        long long days = (span_seconds + SECONDS_IN_DAY - 1) / SECONDS_IN_DAY;
        if (days < 1) days = 1;
        double avg_per_day = total_sum / static_cast<double>(days);

        std::cout << "\n=== Сводка (" << format_timezone_offset() << ") ===\n"
            << "Количество операций:      " << count << "\n"
            << "Дней в периоде:           " << days << "\n"
            << "Общая сумма за период:    " << format_currency_ru(total_sum) << "\n"
            << "Средний расход в день:    " << format_currency_ru(avg_per_day) << "\n"
            << "Самый дорогой расход:     " << format_currency_ru(max_expense->amount)
            << " (" << max_expense->category << ", "
            << format_local_datetime(max_expense->timestamp_utc) << ")\n"
            << "==================================\n";
    }

    void print_menu() {
        std::cout << "\n=============================================\n"
            << "  УЧЁТ ЛИЧНЫХ РАСХОДОВ [" << format_timezone_offset() << "]\n"
            << "=============================================\n"
            << "1. Добавить расход\n"
            << "2. Показать список всех расходов\n"
            << "3. Сводка за период\n"
            << "4. Фильтрация по диапазону дат\n"
            << "5. Сохранить данные в файл (CSV)\n"
            << "6. Загрузить данные из файла (CSV)\n"
            << "0. Выход\n"
            << "Выберите действие: ";
    }
} // namespace
int main() {
    setup_russian_console();
    ExpenseList expenses;
    std::size_t skipped = 0;
    if (load_expenses_csv(DEFAULT_DB_FILE, expenses, skipped)) {
        std::cout << "Загружено записей из '" << DEFAULT_DB_FILE << "': " << expenses.size() << "\n";
    }
    while (true) {
        print_menu();
        std::string choice_str;
        if (!std::getline(std::cin, choice_str)) {
            break;
        }
        choice_str = trim(choice_str);
        if (choice_str == "1") {
            action_add_expense(expenses);
        }
        else if (choice_str == "2") {
            print_expenses_table(expenses);
        }
        else if (choice_str == "3") {
            action_summary(expenses);
        }
        else if (choice_str == "4") {
            action_filter_by_date(expenses);
        }
        else if (choice_str == "5") {
            std::cout << "Введите имя файла [Enter для '" << DEFAULT_DB_FILE << "']: ";
            std::string fname;
            std::getline(std::cin, fname);
            fname = trim(fname);
            if (fname.empty()) fname = DEFAULT_DB_FILE;
            if (save_expenses_csv(fname, expenses)) {
                std::cout << "Успешно сохранено " << expenses.size() << " записей в '" << fname << "'.\n";
            }
            else {
                std::cout << "Ошибка записи в файл '" << fname << "'.\n";
            }
        }
        else if (choice_str == "6") {
            std::cout << "Введите имя файла [Enter для '" << DEFAULT_DB_FILE << "']: ";
            std::string fname;
            std::getline(std::cin, fname);
            fname = trim(fname);
            if (fname.empty()) fname = DEFAULT_DB_FILE;
            std::size_t bad_rows = 0;
            if (load_expenses_csv(fname, expenses, bad_rows)) {
                std::cout << "Загружено " << expenses.size() << " записей из '" << fname << "'.";
                if (bad_rows > 0) {
                    std::cout << " (пропущено некорректных строк: " << bad_rows << ")";
                }
                std::cout << "\n";
            }
            else {
                std::cout << "Не удалось открыть файл '" << fname << "'.\n";
            }
        }
        else if (choice_str == "0") {
            save_expenses_csv(DEFAULT_DB_FILE, expenses);
            std::cout << "Данные сохранены. Выход из программы.\n";
            break;
        }
        else {
            std::cout << "Неизвестный пункт меню. Введите цифру от 0 до 6.\n";
        }
    }
    return 0;
}