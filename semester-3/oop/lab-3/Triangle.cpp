#include "Triangle.h"
#include <cmath>
#include <stdexcept>

namespace {
void checkTriangle(const Point& a, const Point& b, const Point& c) {
    if (!Triangle::isValidTriangle(a, b, c)) {
        throw std::invalid_argument("Points are collinear and do not form a triangle");
    }
}
} // namespace

bool Triangle::isValidTriangle(const Point& a, const Point& b, const Point& c) {
    double cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    return std::abs(cross) > eps;
}

Triangle::Triangle() : Polygon(3), triangleId(nextTriangleId++) {
    triangleCount++;
}

Triangle::Triangle(const Point& a, const Point& b, const Point& c)
    : Polygon((checkTriangle(a, b, c), std::initializer_list<Point>{a, b, c})),
      triangleId(nextTriangleId++) {
    triangleCount++;
}

Triangle::Triangle(double x1, double y1, double x2, double y2, double x3, double y3)
    : Triangle(Point(x1, y1), Point(x2, y2), Point(x3, y3)) {}

Triangle::Triangle(const Triangle& other)
    : Polygon(other), triangleId(nextTriangleId++) {
    triangleCount++;
}

Triangle& Triangle::operator=(const Triangle& other) {
    if (this != &other) {
        Polygon::operator=(other);
    }
    return *this;
}

Triangle::~Triangle() { triangleCount--; }

Point Triangle::getV1() const { return (*this)[0]; }
Point Triangle::getV2() const { return (*this)[1]; }
Point Triangle::getV3() const { return (*this)[2]; }

double Triangle::getSideA() const { return getSideLength(0); }
double Triangle::getSideB() const { return getSideLength(1); }
double Triangle::getSideC() const { return getSideLength(2); }

bool Triangle::isEquilateral() const {
    double a = getSideA(), b = getSideB(), c = getSideC();
    return std::abs(a - b) < eps && std::abs(b - c) < eps;
}

bool Triangle::isIsosceles() const {
    double a = getSideA(), b = getSideB(), c = getSideC();
    return std::abs(a - b) < eps || std::abs(b - c) < eps || std::abs(a - c) < eps;
}

bool Triangle::isRightAngled() const {
    for (int i = 0; i < 3; ++i) {
        if (std::abs(getAngle(i) - pi / 2.0) < 1e-6) {
            return true;
        }
    }
    return false;
}

std::string Triangle::getType() const {
    if (isEquilateral()) {
        return "Equilateral";
    }
    if (isIsosceles()) {
        return "Isosceles";
    }
    return "Scalene";
}

double Triangle::getInradius() const {
    return 2.0 * getArea() / getPerimeter();
}

double Triangle::getCircumradius() const {
    double a = getSideA(), b = getSideB(), c = getSideC();
    return (a * b * c) / (4.0 * getArea());
}

int Triangle::getTriangleCount() { return triangleCount; }
int Triangle::getTriangleId() const { return triangleId; }
