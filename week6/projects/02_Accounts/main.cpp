#include "account.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    Date date(2008, 11, 1);
    SavingsAccount sa1(date, "S3755217", 0.015);
    SavingsAccount sa2(date, "02342342", 0.015);
    CreditAccount ca(date, "C5392394", 10000, 0.0005, 50);
    Account* accounts[] = { &sa1, &sa2, &ca };
    const int n = sizeof(accounts) / sizeof(accounts[0]);

    std::cout << std::fixed << std::setprecision(2)
              << "(d)deposit (w)withdraw (s)show (c)change day (n)next month (e)exit\n";
    std::string line;
    while (true) {
        date.show();
        std::cout << " Total: " << Account::getTotal() << " command> ";
        if (!std::getline(std::cin, line)) {
            break;
        }
        std::cout << '\n';
        std::istringstream input(line);
        std::string cmd;
        input >> cmd;
        if (cmd == "e") {
            break;
        }
        if (cmd == "d" || cmd == "w") {
            int index;
            double amount;
            if (!(input >> index >> amount) || index < 0 || index >= n) {
                std::cout << "Invalid account or amount\n";
                continue;
            }
            if (!std::isfinite(amount) || amount <= 0 || amount > 1e12
                || std::abs(amount * 100 - std::round(amount * 100)) > 1e-6) {
                std::cout << "Invalid amount\n";
                continue;
            }
            std::string desc;
            std::getline(input >> std::ws, desc);
            if (cmd == "d") {
                accounts[index]->deposit(date, amount, desc);
            } else {
                accounts[index]->withdraw(date, amount, desc);
            }
        } else if (cmd == "s") {
            for (int i = 0; i < n; ++i) {
                std::cout << '[' << i << "] ";
                accounts[i]->show();
                std::cout << '\n';
            }
        } else if (cmd == "c") {
            int day;
            if (!(input >> day) || day < 1 || day > date.getMaxDay()) {
                std::cout << "Invalid day\n";
            } else if (day < date.getDay()) {
                std::cout << "You cannot specify a previous day\n";
            } else {
                date = Date(date.getYear(), date.getMonth(), day);
            }
        } else if (cmd == "n") {
            if (date.getMonth() == 12) {
                if (date.getYear() == 9999) {
                    std::cout << "Date limit reached\n";
                    continue;
                }
                date = Date(date.getYear() + 1, 1, 1);
            } else {
                date = Date(date.getYear(), date.getMonth() + 1, 1);
            }
            for (int i = 0; i < n; ++i) {
                accounts[i]->settle(date);
            }
        } else {
            std::cout << "Invalid command\n";
        }
    }
    return 0;
}
