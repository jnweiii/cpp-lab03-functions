#pragma once
#include "accumulator.h"
#include <string>

class Account {
public:
    virtual ~Account() = default;
    const std::string& getId() const { return id; }
    double getBalance() const { return balance; }
    static double getTotal() { return total; }
    virtual void deposit(const Date&, double, const std::string&) = 0;
    virtual void withdraw(const Date&, double, const std::string&) = 0;
    virtual void settle(const Date&) = 0;
    virtual void show() const;
protected:
    Account(const Date& date, const std::string& number);
    void record(const Date& date, double amount, const std::string& desc);
    void error(const std::string& msg) const;
private:
    std::string id;
    double balance;
    static double total;
};

class SavingsAccount : public Account {
public:
    SavingsAccount(const Date& date, const std::string& number, double annualRate);
    double getRate() const { return rate; }
    void deposit(const Date&, double, const std::string&) override;
    void withdraw(const Date&, double, const std::string&) override;
    void settle(const Date&) override;
private:
    Accumulator acc;
    double rate;
};

class CreditAccount : public Account {
public:
    CreditAccount(const Date& date, const std::string& number,
                  double limit, double dailyRate, double annualFee);
    double getCredit() const { return credit; }
    double getRate() const { return rate; }
    double getFee() const { return fee; }
    double getAvailableCredit() const { return credit + getDebt(); }
    void deposit(const Date&, double, const std::string&) override;
    void withdraw(const Date&, double, const std::string&) override;
    void settle(const Date&) override;
    void show() const override;
private:
    double getDebt() const {
        return getBalance() < 0 ? getBalance() : 0;
    }
    Accumulator acc;
    double credit, rate, fee;
};
