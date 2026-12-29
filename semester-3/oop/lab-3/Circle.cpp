#include "Circle.h"

Circle::Circle(const Point& other, double r)
    : Curve(other, r), circleId(nextCircleId++) {
    circleCount++;
}

Circle::Circle(double r) : Circle(Point(0, 0), r) {}

Circle::Circle(double x, double y, double r) : Circle(Point(x, y), r) {}

Circle::Circle(const Circle& other)
    : Curve(other), circleId(nextCircleId++) {
    circleCount++;
}

Circle& Circle::operator=(const Circle& other) {
    if (this != &other) {
        Curve::operator=(other);
    }
    return *this;
}

Circle::~Circle() { circleCount--; }

double Circle::getSmallRadius() const { return getBigRadius(); }
double Circle::getPerimeter() const { return 2.0 * pi * getBigRadius(); }

double Circle::forCalculations(const Point& a) const {
    double r = getBigRadius();
    Point dp = a - getCentre();
    return (dp.x * dp.x + dp.y * dp.y) / (r * r) - 1.0;
}

int Circle::getCircleCount() { return circleCount; }
int Circle::getCircleId() const { return circleId; }
