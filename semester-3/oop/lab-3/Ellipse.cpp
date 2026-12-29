#include "Ellipse.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
double checkRadius(double r) {
    if (r <= 0.0) {
        throw std::invalid_argument("Ellipse semi-axis must be positive");
    }
    return r;
}

double checkFocusRadius(const Point& F1, const Point& F2, double br) {
    double c = Point::distance(F1, F2) / 2.0;
    if (br <= 0.0 || br <= c) {
        throw std::invalid_argument("Ellipse br must be greater than half distance between F1 and F2");
    }
    return br;
}
} // namespace

Ellipse::Ellipse() : Ellipse(Point(0, 0), 10, 5, 0) {}

Ellipse::Ellipse(const Point& F1, const Point& F2, double br)
    : Curve(Point::findMidPoint(F1, F2), checkFocusRadius(F1, F2, br)),
      small_radius(0), angle(0), sa(0), ca(1),
      ellipseId(nextEllipseId++) {
    double a = getBigRadius();
    double c = Point::distance(F1, F2) / 2.0;
    small_radius = std::sqrt(a * a - c * c);

    if (!(F1 == F2)) {
        angle = std::atan2(F1.y - F2.y, F1.x - F2.x);
        ca = std::cos(angle);
        sa = std::sin(angle);
    }
    ellipseCount++;
}

Ellipse::Ellipse(const Point& c, double br) : Ellipse(c, checkRadius(br), br / 2.0, 0) {}

Ellipse::Ellipse(const Point& c, double br, double sr, double angle)
    : Curve(c, std::max(checkRadius(br), checkRadius(sr))),
      small_radius(std::min(br, sr)),
      angle(br < sr ? angle + pi / 2.0 : angle),
      sa(std::sin(this->angle)),
      ca(std::cos(this->angle)),
      ellipseId(nextEllipseId++) {
    ellipseCount++;
}

Ellipse::Ellipse(double br, double sr, double angle)
    : Ellipse(Point(0, 0), br, sr, angle) {}

Ellipse::Ellipse(const Ellipse& other)
    : Curve(other),
      small_radius(other.small_radius),
      angle(other.angle),
      sa(other.sa),
      ca(other.ca),
      ellipseId(nextEllipseId++) {
    ellipseCount++;
}

Ellipse& Ellipse::operator=(const Ellipse& other) {
    if (this != &other) {
        Curve::operator=(other);
        small_radius = other.small_radius;
        angle = other.angle;
        sa = other.sa;
        ca = other.ca;
    }
    return *this;
}

Ellipse::~Ellipse() { ellipseCount--; }

double Ellipse::getAngle() const { return angle; }

Point Ellipse::getFirstFocus() const {
    double a = getBigRadius(), b = getSmallRadius();
    double c = std::sqrt(std::max(0.0, a * a - b * b));
    return Point(getCentre().x + (c * ca), getCentre().y + (c * sa));
}

Point Ellipse::getSecondFocus() const {
    double a = getBigRadius(), b = getSmallRadius();
    double c = std::sqrt(std::max(0.0, a * a - b * b));
    return Point(getCentre().x - (c * ca), getCentre().y - (c * sa));
}

double Ellipse::getSmallRadius() const { return small_radius; }

double Ellipse::getPerimeter() const {
    double a = getBigRadius(), b = getSmallRadius();
    double h = (a - b) / (a + b);
    h *= h;
    return pi * (a + b) * (1.0 + 3.0 * h / (10.0 + std::sqrt(4.0 - 3.0 * h)));
}

bool Ellipse::isCircle() const {
    return std::abs(getBigRadius() - getSmallRadius()) < eps;
}

double Ellipse::forCalculations(const Point& a) const {
    Point c = getCentre();
    double dx = a.x - c.x, dy = a.y - c.y;
    double u = dx * ca + dy * sa;
    double v = -dx * sa + dy * ca;
    double A = getBigRadius(), B = getSmallRadius();
    return (u * u) / (A * A) + (v * v) / (B * B) - 1.0;
}

int Ellipse::getEllipseCount() { return ellipseCount; }
int Ellipse::getEllipseId() const { return ellipseId; }
