#include "circle.h"

Circle::Circle() : centre(), radius(5) {}

Circle::Circle(const Point& O, float r) : centre(O), radius(r) {}

Circle::Circle(const Point& O) : centre(O), radius(5) {}
Circle::Circle(float r) : centre(), radius(r) {}
Circle::~Circle(){}
float Circle::S() const{
    return(3.14 * radius * radius);
}
float Circle::C() const{
    return(2 * 3.14 * radius);
}
float Circle::d() const{
    return(2 * radius);
}
float Circle::distanceX(float x) const{
    return(x - centre.getX());
}
float Circle::distanceY(float y) const{
    return(y - centre.getY());
}
bool Circle::isInCircle(const Point& v) const{
    float dx = distanceX(v.getX());
    float dy = distanceY(v.getY());
    if (((dx*dx)+(dy*dy)) < radius*radius) return true;
    else return false;
}
bool Circle::isOnCircle(const Point& v) const{
    float dx = distanceX(v.getX());
    float dy = distanceY(v.getY());
    if (std::abs(((dx*dx)+(dy*dy))- radius*radius) < 0.001f) return true;
    else return false;
}
void Circle::moveTo(float dx, float dy){
    centre.setX(dx);
    centre.setY(dy);
}
void Circle::moveBy(float dx, float dy){
    centre.setX(centre.getX() + dx);
    centre.setY(centre.getY() + dy);
}

void Circle::operator++(){
    radius++;
}

bool Circle::operator>(const Circle& other) const{
    if (this->S() > other.S()) return true;
    else return false;
}

bool Circle::operator<(const Circle& other) const{
    return other > *this;
}

std::ostream& operator<<(std::ostream& os, const Circle& c){
    os << "Координаты центра(" << c.centre.getX() << ", " << c.centre.getY() << "), Радиус: " << c.radius;
    return os;
}

std::istream& operator>>(std::istream& is, Circle& c){
    float x, y, r;
    is >> x >> y >> r;
    c.centre.setX(x);
    c.centre.setY(y);
    c.radius = r;
    return is;
}
