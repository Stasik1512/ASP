#include "BankAccount.hpp"
#include <cassert>
#include <cctype>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
    bool approx_equal(double a, double b, double eps = 1e-6) {
        return std::fabs(a - b) < eps;
    }
} // namespace

bool BankAccount::isValidOwner(const std::string& name) {
    if (name.empty()) {
        return false;
    }
    bool hasLetter = false;
    for (unsigned char ch : name) {
        if (ch == ' ') {
            continue;
        }
        // Поддержка латинских букв и многобайтовых символов UTF-8 (кириллица)
        if (std::isalpha(ch) || ch >= 0x80) {
            hasLetter = true;
        }
        else {
            return false;
        }
    }
    return hasLetter;
}

bool BankAccount::isValidCurrency(const std::string& curr) {
    return curr == "RUB" || curr == "USD" || curr == "EUR";
}

BankAccount::BankAccount(const std::string& owner, const std::string& currency, double initialBalance)
    : balance_(0.0), isBlocked_(false) {
    setOwner(owner);
    setCurrency(currency);
    if (initialBalance < 0.0) {
        throw std::invalid_argument("Начальный баланс не может быть отрицательным.");
    }
    balance_ = initialBalance;
}

const std::string& BankAccount::getOwner() const { return owner_; }
double BankAccount::getBalance() const { return balance_; }
const std::string& BankAccount::getCurrency() const { return currency_; }
bool BankAccount::isBlocked() const { return isBlocked_; }

void BankAccount::setOwner(const std::string& owner) {
    if (!isValidOwner(owner)) {
        throw std::invalid_argument("Имя владельца должно быть не пустым и содержать только буквы и пробелы.");
    }
    owner_ = owner;
}

void BankAccount::setCurrency(const std::string& currency) {
    if (!isValidCurrency(currency)) {
        throw std::invalid_argument("Недопустимая валюта (разрешены только RUB, USD, EUR).");
    }
    currency_ = currency;
}

void BankAccount::setBlocked(bool blocked) { isBlocked_ = blocked; }
void BankAccount::block() { isBlocked_ = true; }
void BankAccount::unblock() { isBlocked_ = false; }

void BankAccount::deposit(double amount) {
    if (isBlocked_) {
        throw std::logic_error("Операция отклонена: счёт заблокирован.");
    }
    if (amount <= 0.0) {
        throw std::invalid_argument("Сумма пополнения должна быть строго больше 0.");
    }
    balance_ += amount;
}

void BankAccount::withdraw(double amount) {
    if (isBlocked_) {
        throw std::logic_error("Снятие невозможно: счёт заблокирован.");
    }
    if (amount <= 0.0) {
        throw std::invalid_argument("Сумма снятия должна быть строго больше 0.");
    }
    if (amount > balance_) {
        throw std::logic_error("Недостаточно средств на счёте.");
    }
    balance_ -= amount;
}

void run_task1_tests() {
    std::cout << "=== ЗАДАНИЕ 1: Тесты класса BankAccount ===\n";

    // Тест 1: Успешное пополнение
    BankAccount acc("Иван Иванов", "RUB", 1000.0);
    acc.deposit(500.0);
    assert(approx_equal(acc.getBalance(), 1500.0));
    std::cout << "[OK] Тест 1: Успешное пополнение (баланс = " << acc.getBalance() << " " << acc.getCurrency() << ")\n";

    // Тест 2: Снятие больше баланса -> исключение
    bool caughtOverdraft = false;
    try {
        acc.withdraw(2000.0);
    }
    catch (const std::logic_error& e) {
        caughtOverdraft = true;
        std::cout << "[OK] Тест 2: Исключение при снятии больше баланса -> " << e.what() << "\n";
    }
    assert(caughtOverdraft);

    // Тест 3: Неверная валюта -> исключение
    bool caughtInvalidCurrency = false;
    try {
        acc.setCurrency("GBP");
    }
    catch (const std::invalid_argument& e) {
        caughtInvalidCurrency = true;
        std::cout << "[OK] Тест 3: Исключение при неверной валюте -> " << e.what() << "\n";
    }
    assert(caughtInvalidCurrency);

    // Тест 4: Пустое имя владельца -> исключение
    bool caughtEmptyOwner = false;
    try {
        BankAccount badAcc("", "USD");
    }
    catch (const std::invalid_argument& e) {
        caughtEmptyOwner = true;
        std::cout << "[OK] Тест 4: Исключение при пустом имени владельца -> " << e.what() << "\n";
    }
    assert(caughtEmptyOwner);
}
