#pragma once
#include <iosfwd>

class Point {
public:
    Point(int x0, int y0) : x(x0), y(y0) {}
    Point& operator++();
    Point operator++(int);
    Point& operator--();
    Point operator--(int);
    friend std::ostream& operator<<(std::ostream& out, const Point& p);
private:
    int x, y;
};
