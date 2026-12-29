#pragma once
#include "Point.h"

class Figure {
public:
    inline static constexpr double pi = 3.14159265358979323846;
    inline static constexpr double eps = 1e-7;

    Figure() : figureId(nextFigureId++) { figureCount++; }
    Figure(const Figure&) : figureId(nextFigureId++) { figureCount++; }
    Figure& operator=(const Figure&) { return *this; }
    virtual ~Figure() { figureCount--; }

    static int getFigureCount() { return figureCount; }
    int getFigureId() const { return figureId; }

    virtual double getArea() const = 0;
    virtual double getPerimeter() const = 0;

    virtual bool onBoundary(const Point& a) const = 0;
    virtual bool inArea(const Point& a) const = 0;
    virtual void moveTo(const Point& other) = 0;
    virtual void moveBy(double dx, double dy) = 0;

    bool onBoundary(double a, double b) const { return onBoundary(Point(a, b)); }
    bool inArea(double a, double b) const { return inArea(Point(a, b)); }
    void moveTo(double x, double y) { moveTo(Point(x, y)); }

private:
    inline static int figureCount = 0;
    inline static int nextFigureId = 0;
    int figureId;
};
