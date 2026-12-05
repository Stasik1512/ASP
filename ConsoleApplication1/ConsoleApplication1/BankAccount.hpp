#ifndef BANK_ACCOUNT_HPP
#define BANK_ACCOUNT_HPP

#include <string>

class BankAccount {
private:
    std::string owner_;
    double balance_;
    std::string currency_;
    bool isBlocked_;

    static bool isValidOwner(const std::string& name);
    static bool isValidCurrency(const std::string& curr);

public:
    BankAccount(const std::string& owner, const std::string& currency, double initialBalance = 0.0);

    // Геттеры (balance доступен только для чтения)
    const std::string& getOwner() const;
    double getBalance() const;
    const std::string& getCurrency() const;
    bool isBlocked() const;

    // Сеттеры с валидацией
    void setOwner(const std::string& owner);
    void setCurrency(const std::string& currency);
    void setBlocked(bool blocked);

    // Методы управления счётом
    void deposit(double amount);
    void withdraw(double amount);
    void block();
    void unblock();
};

// Запуск 4 обязательных тестов для Задания 1
void run_task1_tests();

#endif // BANK_ACCOUNT_HPP
