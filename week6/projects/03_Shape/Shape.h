#pragma once

class Shape {
public:
    virtual double getArea() const = 0;
    virtual double getPerim() const = 0;
    virtual ~Shape() = default;
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h);
    double getArea() const override;
    double getPerim() const override;
private:
    double width, height;
};

class Circle : public Shape {
public:
    explicit Circle(double r);
    double getArea() const override;
    double getPerim() const override;
private:
    double radius;
};
