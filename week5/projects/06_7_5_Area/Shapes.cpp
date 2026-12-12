#include "Shapes.h"
#include <stdexcept>

double Shape::checkedLength(double length) {
    if (length < 0) {
        throw std::invalid_argument("Length must be nonnegative");
    }
    return length;
}

Rectangle::Rectangle(double w, double h) : Rectangle("Rectangle", w, h) {}

Rectangle::Rectangle(const std::string& label, double w, double h)
    : Shape(label), width(checkedLength(w)), height(checkedLength(h)) {}

double Rectangle::getArea() const {
    return width * height;
}

Circle::Circle(double r) : Shape("Circle"), radius(checkedLength(r)) {}

double Circle::getArea() const {
    constexpr double pi = 3.141592653589793;
    return pi * radius * radius;
}

// 宽和高取相同的值，直接沿用矩形的面积计算方法。
Square::Square(double side) : Rectangle("Square", side, side) {}
