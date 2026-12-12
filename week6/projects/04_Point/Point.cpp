#include "Point.h"
#include <ostream>

Point& Point::operator++() {
    ++x;
    ++y;
    return *this;
}

Point Point::operator++(int) {
    Point old = *this;
    ++(*this);          // 调用前缀版本更新当前对象
    return old;         // 旧值按值返回，不返回局部变量的引用
}

Point& Point::operator--() {
    --x;
    --y;
    return *this;
}

Point Point::operator--(int) {
    Point old = *this;
    --(*this);
    return old;
}

std::ostream& operator<<(std::ostream& out, const Point& p) {
    return out << '(' << p.x << ", " << p.y << ')';
}
