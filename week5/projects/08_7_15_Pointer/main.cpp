#include <iostream>

struct Base1 { int x; };
struct Base2 { float y; };
struct Derived : Base1, Base2 {};

int main() {
    Derived* pd = new Derived;
    pd->x = 1;
    pd->y = 2.0f;
    void* pv = pd;

    // 先按保存时的类型还原，再由编译器定位 Base2 子对象。
    Derived* restored = static_cast<Derived*>(pv);
    Base2* pb = restored;
    std::cout << pd->y << ' ' << pb->y << '\n';

    // 若只需要 Base2，也可以在转为 void* 之前先完成基类转换。
    void* savedBase = static_cast<Base2*>(pd);
    Base2* second = static_cast<Base2*>(savedBase);
    std::cout << std::boolalpha << "Same Base2: " << (pb == second) << '\n';
    pb->y = 3.5f;
    std::cout << "After update: x=" << pd->x << ",y=" << pd->y << '\n';

    delete pd;
    return 0;
}
