#include "point.h"

Point::Point() : x(0), y(0) {}
Point::Point(float nx, float ny) : x(nx), y(ny) {}
Point::Point(const Point& other) : x(other.getX()), y(other.getY()) {}
Point::~Point(){}
float Point::getX() const {
    return x;
}
float Point::getY() const {
    return y;
}
void Point::setX(float dx) {
    x = dx;
}
void Point::setY(float dy) {
    y = dy;
}
