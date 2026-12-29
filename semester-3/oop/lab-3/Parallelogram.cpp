#include "Parallelogram.h"
#include <cmath>
#include <stdexcept>

namespace {
Point makeFourthVertex(const Point& a, const Point& b, const Point& c) {
    if (!Parallelogram::isValidParallelogram(a, b, c)) {
        throw std::invalid_argument("Points are collinear and do not form a parallelogram");
    }
    return a + c - b;
}

void checkFourPoints(const Point& a, const Point& b, const Point& c, const Point& d) {
    if (!Parallelogram::isValidParallelogram(a, b, c, d)) {
        throw std::invalid_argument("Points do not form a valid parallelogram");
    }
}

void checkSidesAndAngle(double a, double b, double angle) {
    if (a <= 0.0 || b <= 0.0) {
        throw std::invalid_argument("Parallelogram sides must be positive");
    }
    if (angle <= Figure::eps || angle >= Figure::pi - Figure::eps) {
        throw std::invalid_argument("Parallelogram angle must be in (0, pi)");
    }
}
} // namespace

// --- Конструкторы и Правило трёх ---

Parallelogram::Parallelogram()
    : Parallelogram(Point(0, 0), Point(4, 0), Point(5, 3)) {}

Parallelogram::Parallelogram(const Point& a, const Point& b, const Point& c)
    : Polygon({a, b, c, makeFourthVertex(a, b, c)}),
      parallelogramId(nextParallelogramId++) {
    parallelogramCount++;
}

Parallelogram::Parallelogram(const Point& a, const Point& b, const Point& c, const Point& d)
    : Polygon((checkFourPoints(a, b, c, d), std::initializer_list<Point>{a, b, c, d})),
      parallelogramId(nextParallelogramId++) {
    parallelogramCount++;
}

Parallelogram::Parallelogram(const Point& origin, double a, double b, double angle, double rot)
    : Parallelogram(
          (checkSidesAndAngle(a, b, angle), origin),
          Point(origin.x + a * std::cos(rot), origin.y + a * std::sin(rot)),
          Point(origin.x + a * std::cos(rot) + b * std::cos(rot + angle),
                origin.y + a * std::sin(rot) + b * std::sin(rot + angle))) {}

Parallelogram::Parallelogram(const Parallelogram& other)
    : Polygon(other), parallelogramId(nextParallelogramId++) {
    parallelogramCount++;
}

Parallelogram& Parallelogram::operator=(const Parallelogram& other) {
    if (this != &other) {
        Polygon::operator=(other);
    }
    return *this;
}

Parallelogram::~Parallelogram() { parallelogramCount--; }

// --- Валидаторы ---

bool Parallelogram::isValidParallelogram(const Point& a, const Point& b, const Point& c) {
    double cross = (b.x - a.x) * (c.y - b.y) - (b.y - a.y) * (c.x - b.x);
    return std::abs(cross) > eps;
}

bool Parallelogram::isValidParallelogram(const Point& a, const Point& b, const Point& c, const Point& d) {
    if (!isValidParallelogram(a, b, c)) {
        return false;
    }
    Point expectedD = a + c - b;
    return Point::distance(d, expectedD) < eps;
}

bool Parallelogram::isValidRectangle(const Point& a, const Point& b, const Point& c) {
    if (!isValidParallelogram(a, b, c)) {
        return false;
    }
    return std::abs(Point::getAngle(a, b, c) - pi / 2.0) < 1e-6;
}

bool Parallelogram::isValidRectangle(const Point& a, const Point& b, const Point& c, const Point& d) {
    return isValidParallelogram(a, b, c, d) && isValidRectangle(a, b, c);
}

bool Parallelogram::isValidRhombus(const Point& a, const Point& b, const Point& c) {
    if (!isValidParallelogram(a, b, c)) {
        return false;
    }
    return std::abs(Point::distance(a, b) - Point::distance(b, c)) < eps;
}

bool Parallelogram::isValidRhombus(const Point& a, const Point& b, const Point& c, const Point& d) {
    return isValidParallelogram(a, b, c, d) && isValidRhombus(a, b, c);
}

bool Parallelogram::isValidSquare(const Point& a, const Point& b, const Point& c) {
    return isValidRectangle(a, b, c) && isValidRhombus(a, b, c);
}

bool Parallelogram::isValidSquare(const Point& a, const Point& b, const Point& c, const Point& d) {
    return isValidParallelogram(a, b, c, d) && isValidSquare(a, b, c);
}

// --- Фабрики ---

Parallelogram Parallelogram::createRectangle(double a, double b, const Point& origin, double rot) {
    if (a <= 0.0 || b <= 0.0) {
        throw std::invalid_argument("Rectangle sides must be positive");
    }
    return Parallelogram(origin, a, b, pi / 2.0, rot);
}

Parallelogram Parallelogram::createRectangle(const Point& a, const Point& b, const Point& c) {
    if (!isValidRectangle(a, b, c)) {
        throw std::invalid_argument("Points do not form a rectangle");
    }
    return Parallelogram(a, b, c);
}

Parallelogram Parallelogram::createRectangle(const Point& a, const Point& b, const Point& c, const Point& d) {
    if (!isValidRectangle(a, b, c, d)) {
        throw std::invalid_argument("Points do not form a rectangle");
    }
    return Parallelogram(a, b, c, d);
}

Parallelogram Parallelogram::createRhombus(double side, double angle, const Point& origin, double rot) {
    checkSidesAndAngle(side, side, angle);
    return Parallelogram(origin, side, side, angle, rot);
}

Parallelogram Parallelogram::createRhombus(const Point& a, const Point& b, const Point& c) {
    if (!isValidRhombus(a, b, c)) {
        throw std::invalid_argument("Points do not form a rhombus");
    }
    return Parallelogram(a, b, c);
}

Parallelogram Parallelogram::createRhombus(const Point& a, const Point& b, const Point& c, const Point& d) {
    if (!isValidRhombus(a, b, c, d)) {
        throw std::invalid_argument("Points do not form a rhombus");
    }
    return Parallelogram(a, b, c, d);
}

Parallelogram Parallelogram::createSquare(double side, const Point& origin, double rot) {
    if (side <= 0.0) {
        throw std::invalid_argument("Square side must be positive");
    }
    return Parallelogram(origin, side, side, pi / 2.0, rot);
}

Parallelogram Parallelogram::createSquare(const Point& a, const Point& b, const Point& c) {
    if (!isValidSquare(a, b, c)) {
        throw std::invalid_argument("Points do not form a square");
    }
    return Parallelogram(a, b, c);
}

Parallelogram Parallelogram::createSquare(const Point& a, const Point& b, const Point& c, const Point& d) {
    if (!isValidSquare(a, b, c, d)) {
        throw std::invalid_argument("Points do not form a square");
    }
    return Parallelogram(a, b, c, d);
}

// --- Геометрия и проверки типов ---

double Parallelogram::getSideA() const { return getSideLength(0); }
double Parallelogram::getSideB() const { return getSideLength(1); }
double Parallelogram::getHeightA() const { return getArea() / getSideA(); }
double Parallelogram::getHeightB() const { return getArea() / getSideB(); }
double Parallelogram::getDiagonal1() const { return Point::distance((*this)[0], (*this)[2]); }
double Parallelogram::getDiagonal2() const { return Point::distance((*this)[1], (*this)[3]); }

bool Parallelogram::isRectangle() const {
    return std::abs(getAngle(0) - pi / 2.0) < 1e-6;
}

bool Parallelogram::isRhombus() const {
    return std::abs(getSideA() - getSideB()) < eps;
}

bool Parallelogram::isSquare() const {
    return isRectangle() && isRhombus();
}

int Parallelogram::getParallelogramCount() { return parallelogramCount; }
int Parallelogram::getParallelogramId() const { return parallelogramId; }
