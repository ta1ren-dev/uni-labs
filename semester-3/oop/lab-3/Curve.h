#pragma once
#include "Figure.h"
#include "Point.h"

class Curve : public Figure {
public:
    explicit Curve(const Point& other = Point(0, 0), double br = 10);
    explicit Curve(double br);
    Curve(double x, double y, double br = 10);

    Curve(const Curve& other);
    Curve& operator=(const Curve& other);
    ~Curve() override;

    Point getCentre() const;
    double getBigRadius() const;
    virtual double getSmallRadius() const = 0;
    double getArea() const override;

    using Figure::moveTo;
    using Figure::onBoundary;
    using Figure::inArea;

    void moveTo(const Point& other) override;
    void moveBy(double dx, double dy) override;

    bool onBoundary(const Point& a) const override;
    bool inArea(const Point& a) const override;

    static int getCurveCount();
    int getCurveId() const;

protected:
    virtual double forCalculations(const Point& a) const = 0;

private:
    Point centre;
    double big_radius;
    inline static int curveCount = 0;
    inline static int nextCurveId = 0;
    int curveId;
};
