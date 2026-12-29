#pragma once
#include "Polygon.h"
#include <string>

class Triangle : public Polygon {
public:
    Triangle();
    Triangle(const Point& a, const Point& b, const Point& c);
    Triangle(double x1, double y1, double x2, double y2, double x3, double y3);

    Triangle(const Triangle& other);
    Triangle& operator=(const Triangle& other);
    ~Triangle() override;

    Point getV1() const;
    Point getV2() const;
    Point getV3() const;

    double getSideA() const;
    double getSideB() const;
    double getSideC() const;

    bool isEquilateral() const;
    bool isIsosceles() const;
    bool isRightAngled() const;
    std::string getType() const;

    double getInradius() const;
    double getCircumradius() const;

    static bool isValidTriangle(const Point& a, const Point& b, const Point& c);
    static int getTriangleCount();
    int getTriangleId() const;

private:
    inline static int triangleCount = 0;
    inline static int nextTriangleId = 0;
    int triangleId;
};
