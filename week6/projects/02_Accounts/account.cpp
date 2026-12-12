#include "account.h"
#include <cmath>
#include <iostream>

double Account::total = 0;

Account::Account(const Date& date, const std::string& number)
    : id(number), balance(0) {
    date.show();
    std::cout << " #" << id << " created\n";
}

void Account::record(const Date& date, double amount, const std::string& desc) {
    amount = std::round(amount * 100) / 100;  // 本次入账金额取到分
    balance = std::round((balance + amount) * 100) / 100;
    total = std::round((total + amount) * 100) / 100;
    date.show();
    std::cout << " #" << id << ' ' << amount << ' ' << balance
              << ' ' << desc << '\n';
}

void Account::show() const {
    std::cout << id << " Balance: " << balance;
}

void Account::error(const std::string& msg) const {
    std::cout << '#' << id << " Error: " << msg << '\n';
}

SavingsAccount::SavingsAccount(const Date& date, const std::string& number,
                               double annualRate)
    : Account(date, number), acc(date, 0), rate(annualRate) {}

void SavingsAccount::deposit(const Date& date, double amount, const std::string& desc) {
    record(date, amount, desc);
    acc.change(date, getBalance());
}

void SavingsAccount::withdraw(const Date& date, double amount, const std::string& desc) {
    if (amount > getBalance()) {
        error("Insufficient balance");
        return;
    }
    record(date, -amount, desc);
    acc.change(date, getBalance());
}

void SavingsAccount::settle(const Date& date) {
    if (date.getMonth() == 1) {
        int days = date - Date(date.getYear() - 1, 1, 1);
        double interest = acc.getSum(date) * rate / days;
        if (interest != 0) {
            record(date, interest, "interest");
        }
        acc.reset(date, getBalance());
    }
}

CreditAccount::CreditAccount(const Date& date, const std::string& number,
                             double limit, double dailyRate, double annualFee)
    : Account(date, number), acc(date, 0),
      credit(limit), rate(dailyRate), fee(annualFee) {}

void CreditAccount::deposit(const Date& date, double amount, const std::string& desc) {
    record(date, amount, desc);
    acc.change(date, getDebt());
}

void CreditAccount::withdraw(const Date& date, double amount, const std::string& desc) {
    if (amount > credit + getBalance()) {
        error("Credit limit exceeded");
        return;
    }
    record(date, -amount, desc);
    acc.change(date, getDebt());
}

void CreditAccount::settle(const Date& date) {
    // 欠款按负数累计，乘以日利率得到要从余额扣除的利息。
    double interest = acc.getSum(date) * rate;
    if (interest != 0) {
        record(date, interest, "interest");
    }
    if (date.getMonth() == 1) {
        record(date, -fee, "annual fee");
    }
    acc.reset(date, getDebt());
}

void CreditAccount::show() const {
    Account::show();
    std::cout << " Available credit: " << getAvailableCredit();
}
