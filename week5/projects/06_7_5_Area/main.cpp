#include "Shapes.h"
#include <iomanip>
#include <iostream>
#include <stdexcept>

int main() {
    const Rectangle rect(3, 4);
    const Circle circle(2);
    const Square square(5);
    std::cout << std::fixed << std::setprecision(4);
    std::cout << rect.getName() << ": " << rect.getArea() << '\n';
    std::cout << circle.getName() << ": " << circle.getArea() << '\n';
    std::cout << square.getName() << ": " << square.getArea() << '\n';

    const Rectangle flat(0, 4);
    std::cout << "Zero width: " << flat.getArea() << '\n';
    try {
        const Circle invalid(-1);
        std::cout << invalid.getArea() << '\n';
        return 1;  // 负半径应当被拒绝。
    } catch (const std::invalid_argument& error) {
        std::cout << "Negative radius: " << error.what() << '\n';
    }
    return 0;
}
