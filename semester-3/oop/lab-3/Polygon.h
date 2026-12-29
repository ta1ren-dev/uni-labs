#pragma once
#include "Figure.h"
#include "Point.h"
#include <initializer_list>

class Polygon : public Figure {
public:
    explicit Polygon(int n = 3);
    Polygon(const Point* v, int n);
    Polygon(std::initializer_list<Point> list);
    Polygon(const Polygon& other);
    ~Polygon() override;

    Polygon& operator=(const Polygon& other);

    double getPerimeter() const override;
    double getArea() const override;
    double getSignedArea() const;
    Point getCentroid() const;
    int getVerticesCount() const;
    double getSideLength(int index) const;
    double getAngle(int index) const;
    bool isConvex() const;

    using Figure::moveTo;
    using Figure::inArea;
    using Figure::onBoundary;

    void moveTo(const Point& other) override;
    void moveBy(double dx, double dy) override;

    bool inArea(const Point& a) const override;
    bool onBoundary(const Point& a) const override;

    const Point& operator[](int index) const;

    static int getPolygonCount();
    int getPolygonId() const;

private:
    int verticesCount;
    Point* vertices;
    inline static int polygonCount = 0;
    inline static int nextPolygonId = 0;
    int polygonId;
};
