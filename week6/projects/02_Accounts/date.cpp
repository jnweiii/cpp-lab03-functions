#include "date.h"
#include <iostream>
#include <stdexcept>

// 平年每月开始前已经过的天数，末项标记全年天数。
constexpr int before[] = { 0, 31, 59, 90, 120, 151, 181,
                           212, 243, 273, 304, 334, 365 };

Date::Date(int y, int m, int d) : year(y), month(m), day(d) {
    if (y < 1 || y > 9999 || m < 1 || m > 12 || d < 1 || d > getMaxDay()) {
        throw std::invalid_argument("Invalid date");
    }
    int years = year - 1;
    totalDays = 365 * years + years / 4 - years / 100 + years / 400;
    totalDays += before[month - 1] + day;
    if (month > 2 && isLeapYear()) {
        ++totalDays;
    }
}

int Date::getMaxDay() const {
    if (month == 2 && isLeapYear()) {
        return 29;
    }
    return before[month] - before[month - 1];
}

bool Date::isLeapYear() const {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

void Date::show() const {
    std::cout << year << '-' << month << '-' << day;
}
