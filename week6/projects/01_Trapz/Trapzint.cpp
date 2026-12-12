#include "Trapzint.h"
#include <cmath>
#include <stdexcept>

double MyFunction::operator()(double x) const {
    return std::log(1.0 + x) / (1.0 + x * x);
}

double Trapz::operator()(double a, double b, double eps) const {
    if (!(eps > 0.0)) {
        throw std::invalid_argument("eps must be positive");
    }
    int n = 1;
    double h = b - a;
    double tn = h * (f(a) + f(b)) / 2.0;
    // 每次只计算旧区间中点，原有节点的贡献由 tn 复用。
    for (int round = 0; round < 24; ++round) {
        double sum = 0.0;
        for (int k = 0; k < n; ++k) {
            double x = a + (k + 0.5) * h;
            sum += f(x);
        }
        double t2n = (tn + h * sum) / 2.0;
        if (std::abs(t2n - tn) < eps) {
            return t2n;
        }
        tn = t2n;
        n *= 2;
        h /= 2.0;
    }
    throw std::runtime_error("Refinement limit reached");
}
