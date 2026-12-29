#pragma once
#include "Curve.h"

class Circle : public Curve {
public:
    explicit Circle(const Point& other = Point(0, 0), double r = 10);
    explicit Circle(double r);
    Circle(double x, double y, double r = 10);

    Circle(const Circle& other);
    Circle& operator=(const Circle& other);
    ~Circle() override;

    double getSmallRadius() const override;
    double getPerimeter() const override;

    static int getCircleCount();
    int getCircleId() const;

protected:
    double forCalculations(const Point& a) const override;

private:
    inline static int circleCount = 0;
    inline static int nextCircleId = 0;
    int circleId;
};
