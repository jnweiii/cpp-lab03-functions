#include <iostream>
#include <type_traits>

class Base {
public:
    Base(int i) : a(i) {}

protected:
    int a;
};

class Derived : public Base {
public:
#ifdef SHOW_MISSING_BASE_CALL
    // 课件原写法。仅用于单独验证缺少 Base() 的编译错误。
    Derived() : b(0) {}
    Derived(int i) : b(i) {}
#else
    Derived() : Base(0), b(0) {}
    Derived(int i) : Base(i), b(i) {}
#endif

    void Print() const {
        std::cout << "a=" << a << ",b=" << b << '\n';
    }

private:
    int b;
};

int main() {
    std::cout << std::boolalpha << "Base default constructible: "
              << std::is_default_constructible_v<Base> << '\n';
    Derived d1;
    Derived d2(12);
    d1.Print();
    d2.Print();
    return 0;
}
