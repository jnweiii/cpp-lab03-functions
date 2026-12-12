#pragma once
#include <string>

class Shape {
public:
    const std::string& getName() const { return name; }

protected:
    explicit Shape(const std::string& label) : name(label) {}
    static double checkedLength(double length);

private:
    std::string name;
};

class Rectangle : public Shape {
public:
    Rectangle(double width, double height);
    double getArea() const;

protected:
    Rectangle(const std::string& label, double width, double height);

private:
    double width;
    double height;
};

class Circle : public Shape {
public:
    explicit Circle(double radius);
    double getArea() const;

private:
    double radius;
};

class Square : public Rectangle {
public:
    explicit Square(double side);
};
