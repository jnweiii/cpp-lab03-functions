#include <iostream>

class BaseClass {
public:
    void fn1() const { std::cout << "BaseClass::fn1\n"; }
    void fn2() const { std::cout << "BaseClass::fn2\n"; }
};

class DerivedClass : public BaseClass {
public:
    void fn1() const { std::cout << "DerivedClass::fn1\n"; }
    void fn2() const { std::cout << "DerivedClass::fn2\n"; }
};

int main() {
    DerivedClass obj;
    BaseClass* pb = &obj;
    DerivedClass* pd = &obj;

    std::cout << "Object:\n";
    obj.fn1();
    obj.fn2();
    // 两个指针来自同一对象，非虚函数按表达式的静态类型选择。
    std::cout << "BaseClass*:\n";
    pb->fn1();
    pb->fn2();
    std::cout << "DerivedClass*:\n";
    pd->fn1();
    pd->fn2();
    return 0;
}
