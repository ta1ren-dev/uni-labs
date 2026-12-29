#pragma once
class Point{
    public:
        Point();
        Point(float nx, float ny);
        Point(const Point& other);
        ~Point();
        float getX() const;
        float getY() const;
        void setX(float dx);
        void setY(float dy);
    private:
        float x, y;
};