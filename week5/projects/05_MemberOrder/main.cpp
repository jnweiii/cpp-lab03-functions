#include <iostream>

class B1 {
public:
    B1(int i) { std::cout << "constructing B1 " << i << '\n'; }
};

class B2 {
public:
    B2(int j) { std::cout << "constructing B2 " << j << '\n'; }
};

class B3 {
public:
    B3() { std::cout << "constructing B3 *\n"; }
};

class C : public B2, public B1, public B3 {
public:
    // 按课件打乱列表顺序，B3 和 memberB3 都调用无参构造函数。
    C(int a, int b, int c, int d)
        : B1(a), memberB2(d), memberB1(c), B2(b) {}

private:
    B1 memberB1;
    B2 memberB2;
    B3 memberB3;
};

int main() {
    C obj(1, 2, 3, 4);
    return 0;
}
