#include "Curve.h"
#include <cmath>
#include <stdexcept>

Curve::Curve(const Point& other, double br)
    : centre(other), big_radius(br), curveId(nextCurveId++) {
    if (br <= 0.0) {
        throw std::invalid_argument("Curve radius must be positive");
    }
    curveCount++;
}

Curve::Curve(double br) : Curve(Point(0, 0), br) {}

Curve::Curve(double x, double y, double br) : Curve(Point(x, y), br) {}

Curve::Curve(const Curve& other)
    : Figure(other), centre(other.centre), big_radius(other.big_radius), curveId(nextCurveId++) {
    curveCount++;
}

Curve& Curve::operator=(const Curve& other) {
    if (this != &other) {
        Figure::operator=(other);
        centre = other.centre;
        big_radius = other.big_radius;
    }
    return *this;
}

Curve::~Curve() { curveCount--; }

Point Curve::getCentre() const { return centre; }
double Curve::getBigRadius() const { return big_radius; }
double Curve::getArea() const { return pi * getBigRadius() * getSmallRadius(); }

void Curve::moveTo(const Point& other) { centre.moveTo(other); }
void Curve::moveBy(double dx, double dy) { centre.moveBy(dx, dy); }

bool Curve::onBoundary(const Point& a) const { return std::abs(forCalculations(a)) < eps; }
bool Curve::inArea(const Point& a) const { return forCalculations(a) < -eps; }

int Curve::getCurveCount() { return curveCount; }
int Curve::getCurveId() const { return curveId; }
