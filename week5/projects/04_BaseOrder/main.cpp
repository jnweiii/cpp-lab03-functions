#include <iostream>

class A {
public:
    A(int i) : a(i) { std::cout << "A Constructor\n"; }
    void disp() const { std::cout << "a=" << a << '\n'; }
    ~A() { std::cout << "A Destructor\n"; }

private:
    int a;
};

class B {
public:
    B(int j) : b(j) { std::cout << "B Constructor\n"; }
    void disp() const { std::cout << "b=" << b << '\n'; }
    ~B() { std::cout << "B Destructor\n"; }

private:
    int b;
};

class C : public B, public A {
public:
    // 按课件故意先写 A，实际构造顺序由上面的 B、A 决定。
    C(int k) : A(k + 2), B(k - 2), c(k) {
        std::cout << "C Constructor\n";
    }

    void disp() const {
        A::disp();
        B::disp();
        std::cout << "c=" << c << '\n';
    }

    ~C() { std::cout << "C Destructor\n"; }

private:
    int c;
};

int main() {
    C obj(10);
    obj.disp();
    return 0;
}
