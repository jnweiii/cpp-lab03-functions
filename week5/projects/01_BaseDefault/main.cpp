#include <iostream>

class Base {
public:
    Base() : a(0) {}
    Base(int i) : a(i) {}

protected:
    int a;
};

class Derived : public Base {
public:
    Derived() : b(0) {}
    // 没有写 Base(i)，因此这里仍然调用 Base()。
    Derived(int i) : b(i) {}

    void Print() const {
        std::cout << "a=" << a << ",b=" << b << '\n';
    }

private:
    int b;
};

int main() {
    Derived d1;
    Derived d2(12);
    d1.Print();
    d2.Print();
    return 0;
}
