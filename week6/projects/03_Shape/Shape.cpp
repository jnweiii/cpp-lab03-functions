#include "Shape.h"
#include <stdexcept>

constexpr double pi = 3.141592653589793;

Rectangle::Rectangle(double w, double h) : width(w), height(h) {
    if (w < 0 || h < 0) {
        throw std::invalid_argument("Negative side length");
    }
}

double Rectangle::getArea() const {
    return width * height;
}

double Rectangle::getPerim() const {
    return 2 * (width + height);
}

Circle::Circle(double r) : radius(r) {
    if (r < 0) {
        throw std::invalid_argument("Negative radius");
    }
}

double Circle::getArea() const {
    return pi * radius * radius;
}

double Circle::getPerim() const {
    return 2 * pi * radius;
}
