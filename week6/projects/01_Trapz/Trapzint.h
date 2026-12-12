#pragma once

// 用函数调用运算符表示一元函数和定积分算法。
class Function {
public:
    virtual double operator()(double x) const = 0;
    virtual ~Function() = default;
};

class MyFunction : public Function {
public:
    double operator()(double x) const override;
};

class Integration {
public:
    virtual double operator()(double a, double b, double eps) const = 0;
    virtual ~Integration() = default;
};

class Trapz : public Integration {
public:
    explicit Trapz(const Function& function) : f(function) {}
    double operator()(double a, double b, double eps) const override;
private:
    const Function& f;  // 引用已有对象，被积函数的生存期须覆盖积分过程
};
