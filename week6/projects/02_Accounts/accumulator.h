#pragma once
#include "date.h"

// 每段时间的数值乘以持续天数，再将各段累加。
class Accumulator {
public:
    Accumulator(const Date& date, double initial)
        : lastDate(date), value(initial), sum(0) {}

    double getSum(const Date& date) const {
        return sum + value * (date - lastDate);
    }

    void change(const Date& date, double newValue) {
        sum = getSum(date);
        lastDate = date;
        value = newValue;
    }

    void reset(const Date& date, double newValue) {
        lastDate = date;
        value = newValue;
        sum = 0;
    }
private:
    Date lastDate;
    double value, sum;
};
