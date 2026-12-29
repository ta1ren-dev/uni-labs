#pragma once
#include <algorithm>
#include <cmath>
#include <stdexcept>

struct Point {
    double x, y;

    Point(double nx = 0, double ny = 0) : x(nx), y(ny) { pointCount++; }
    Point(const Point& other) : x(other.x), y(other.y) { pointCount++; }
    Point& operator=(const Point& other) = default;
    ~Point() { pointCount--; }

    Point operator+(const Point& other) const { return Point(x + other.x, y + other.y); }
    Point& operator+=(const Point& other) { x += other.x; y += other.y; return *this; }
    Point operator-(const Point& other) const { return Point(x - other.x, y - other.y); }
    Point& operator-=(const Point& other) { x -= other.x; y -= other.y; return *this; }
    Point operator*(double scale) const { return Point(x * scale, y * scale); }
    Point& operator*=(double scale) { x *= scale; y *= scale; return *this; }

    Point operator/(double scale) const {
        if (std::abs(scale) < 1e-12) {throw std::invalid_argument("Point::operator/: division by zero");}
        return Point(x / scale, y / scale);
    }

    Point& operator/=(double scale) {
        if (std::abs(scale) < 1e-12) {throw std::invalid_argument("Point::operator/=: division by zero");}
        x /= scale;y /= scale;
        return *this;
    }

    bool operator==(const Point& other) const { return distanceTo(other) < 1e-9; }
    bool operator!=(const Point& other) const { return !(*this == other); }

    static double distance(const Point& a, const Point& b) {
        return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
    }
    double distanceTo(const Point& other) const { return distance(*this, other); }

    static Point findMidPoint(const Point& a, const Point& b) { return (a + b) / 2.0; }
    Point findMidPointTo(const Point& other) const { return (*this + other) / 2.0; }

    void moveTo(double nx, double ny) { x = nx; y = ny; }
    void moveBy(double dx, double dy) { x += dx; y += dy; }
    void moveTo(const Point& other) { x = other.x; y = other.y; }

    static void toOrigin(Point& other) { other *= 0; }
    void moveToOrigin() { *this *= 0; }

    static double getAngle(const Point& A, const Point& B, const Point& C) {
        Point ba = A - B;
        Point bc = C - B;
        double len1 = std::sqrt(ba.x * ba.x + ba.y * ba.y);
        double len2 = std::sqrt(bc.x * bc.x + bc.y * bc.y);
        if (len1 < 1e-12 || len2 < 1e-12) {throw std::invalid_argument("Point::getAngle: degenerate zero-length side");}
        double dot = ba.x * bc.x + ba.y * bc.y;
        double cosValue = std::clamp(dot / (len1 * len2), -1.0, 1.0);
        return std::acos(cosValue);
    }

    static int getPointCount() { return pointCount; }

private:
    inline static int pointCount = 0;
};
