#pragma once
#include "Curve.h"

class Ellipse : public Curve {
public:
    Ellipse();
    Ellipse(const Point& F1, const Point& F2, double br);
    Ellipse(const Point& c, double br);
    Ellipse(const Point& c, double br, double sr, double angle = 0);
    Ellipse(double br, double sr, double angle = 0);

    Ellipse(const Ellipse& other);
    Ellipse& operator=(const Ellipse& other);
    ~Ellipse() override;

    double getAngle() const;
    Point getFirstFocus() const;
    Point getSecondFocus() const;
    double getSmallRadius() const override;
    double getPerimeter() const override;

    bool isCircle() const;

    static int getEllipseCount();
    int getEllipseId() const;

protected:
    double forCalculations(const Point& a) const override;

private:
    double small_radius, angle, sa, ca;
    inline static int ellipseCount = 0;
    inline static int nextEllipseId = 0;
    int ellipseId;
};
