#pragma once
#include "Polygon.h"

class Parallelogram : public Polygon {
public:
    Parallelogram();
    Parallelogram(const Point& a, const Point& b, const Point& c);
    Parallelogram(const Point& a, const Point& b, const Point& c, const Point& d);
    Parallelogram(const Point& origin, double a, double b, double angle, double rot = 0);

    Parallelogram(const Parallelogram& other);
    Parallelogram& operator=(const Parallelogram& other);
    ~Parallelogram() override;

    // Фабрики с валидацией параметров ДО создания объекта
    static Parallelogram createRectangle(double a, double b, const Point& origin = Point(0, 0), double rot = 0);
    static Parallelogram createRectangle(const Point& a, const Point& b, const Point& c);
    static Parallelogram createRectangle(const Point& a, const Point& b, const Point& c, const Point& d);

    static Parallelogram createRhombus(double side, double angle, const Point& origin = Point(0, 0), double rot = 0);
    static Parallelogram createRhombus(const Point& a, const Point& b, const Point& c);
    static Parallelogram createRhombus(const Point& a, const Point& b, const Point& c, const Point& d);

    static Parallelogram createSquare(double side, const Point& origin = Point(0, 0), double rot = 0);
    static Parallelogram createSquare(const Point& a, const Point& b, const Point& c);
    static Parallelogram createSquare(const Point& a, const Point& b, const Point& c, const Point& d);

    // Валидаторы
    static bool isValidParallelogram(const Point& a, const Point& b, const Point& c);
    static bool isValidParallelogram(const Point& a, const Point& b, const Point& c, const Point& d);

    static bool isValidRectangle(const Point& a, const Point& b, const Point& c);
    static bool isValidRectangle(const Point& a, const Point& b, const Point& c, const Point& d);

    static bool isValidRhombus(const Point& a, const Point& b, const Point& c);
    static bool isValidRhombus(const Point& a, const Point& b, const Point& c, const Point& d);

    static bool isValidSquare(const Point& a, const Point& b, const Point& c);
    static bool isValidSquare(const Point& a, const Point& b, const Point& c, const Point& d);

    double getSideA() const;
    double getSideB() const;
    double getHeightA() const;
    double getHeightB() const;
    double getDiagonal1() const;
    double getDiagonal2() const;

    bool isRectangle() const;
    bool isRhombus() const;
    bool isSquare() const;

    static int getParallelogramCount();
    int getParallelogramId() const;

private:
    inline static int parallelogramCount = 0;
    inline static int nextParallelogramId = 0;
    int parallelogramId;
};
