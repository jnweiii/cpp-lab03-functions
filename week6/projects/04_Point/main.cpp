#include "Point.h"
#include <iostream>

int main() {
    Point p(2, -1);
    std::cout << "start  " << p << '\n';

    Point& a = ++p;
    std::cout << "++p  result " << a << "  now " << p << '\n';
    Point b = p++;
    std::cout << "p++  result " << b << "  now " << p << '\n';

    Point& c = --p;
    std::cout << "--p  result " << c << "  now " << p << '\n';
    Point d = p--;
    std::cout << "p--  result " << d << "  now " << p << '\n';

    // 前缀返回 p 的引用，后缀得到的 b 和 d 保留各自的旧坐标。
    std::cout << std::boolalpha
              << "prefix refers to p: " << (&a == &p && &c == &p) << '\n'
              << "saved copies: " << b << "  " << d << '\n';
    return 0;
}
