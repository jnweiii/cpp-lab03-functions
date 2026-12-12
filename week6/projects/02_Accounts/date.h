#pragma once

class Date {
public:
    Date(int y, int m, int d);
    int getYear() const { return year; }
    int getMonth() const { return month; }
    int getDay() const { return day; }
    int getMaxDay() const;
    bool isLeapYear() const;
    void show() const;
    int operator-(const Date& other) const {
        return totalDays - other.totalDays;
    }
private:
    int year, month, day;
    int totalDays;  // 公元 1 年 1 月 1 日记为第 1 天
};
