#pragma once
#include "point.h"
#include <iostream>
#include <cmath>
class Circle{
    public:
        Circle();
        Circle(const Point& O, float r);
        Circle(const Point& O);
        Circle(float r);
        ~Circle();
        float S() const;
        float C() const;
        float d() const;
        float distanceX(float x) const;
        float distanceY(float y) const;
        bool isInCircle(const Point& v) const;
        bool isOnCircle(const Point& v) const; 
        void moveTo(float dx, float dy);
        void moveBy(float dx, float dy);
        void operator++();
        bool operator>(const Circle& other) const;
        bool operator<(const Circle& other) const;
        friend std::ostream& operator<<(std::ostream& os, const Circle& c);
        friend std::istream& operator>>(std::istream& is, Circle& c);
    private:
        Point centre;
        float radius;
};