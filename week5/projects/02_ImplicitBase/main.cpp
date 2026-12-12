#include <iostream>
#include <type_traits>

class Base {
protected:
    int a;
};

class Derived : public Base {
public:
    Derived() : b(0) {}
    Derived(int i) : b(i) {}

    int getB() const { return b; }
    void setA(int value) { a = value; }

    void Print() const {
        std::cout << "a=" << a << ",b=" << b << '\n';
    }

private:
    int b;
};

int main() {
    Derived d1;
    Derived d2(12);
    std::cout << std::boolalpha << "Base default constructible: "
              << std::is_default_constructible_v<Base> << '\n';
    // 此时只读 b。隐式默认构造函数没有给 int a 赋值。
    std::cout << "Before setA: b1=" << d1.getB()
              << ",b2=" << d2.getB() << '\n';

    d1.setA(3);
    d2.setA(4);
    std::cout << "After setA:\n";
    d1.Print();
    d2.Print();
    return 0;
}
