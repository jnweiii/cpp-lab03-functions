#include "Trapzint.h"
#include <cmath>
#include <iomanip>
#include <iostream>

int main() {
    MyFunction f;
    Trapz trapz(f);
    const Integration& integrate = trapz;
    const double eps = 1e-7;

    // 第 14 页示例取下限 0，第 10 页公式取下限 1，分别计算。
    double whole = integrate(0, 2, eps);
    double right = integrate(1, 2, eps);
    double left = integrate(0, 1, eps);
    double diff = std::abs(whole - (left + right));

    std::cout << std::setprecision(7)
              << "TRAPZ Int: " << whole << "  [0, 2]\n"
              << "Int [1, 2]: " << right << '\n'
              << "Int [0, 1]: " << left << '\n'
              << "Additivity difference: " << diff << '\n';
    return diff < eps ? 0 : 1;
}
