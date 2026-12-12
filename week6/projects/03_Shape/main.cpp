#include "Shape.h"
#include <iomanip>
#include <iostream>

int main() {
    Rectangle rectangle(3, 4);
    Circle circle(3);
    Circle zero(0);
    const Shape* shapes[] = { &rectangle, &circle, &zero };
    const char* names[] = { "Rectangle(3,4)", "Circle(3)", "Circle(0)" };

    std::cout << std::fixed << std::setprecision(4);
    for (int i = 0; i < 3; ++i) {
        const Shape* p = shapes[i];
        double area = p->getArea();
        double perimeter = p->getPerim();
        std::cout << names[i] << "  area = " << area
                  << "  perimeter = " << perimeter << '\n';
    }
    return 0;
}
