#include "Polygon.h"
#include <cmath>
#include <stdexcept>

namespace {
bool onSegment(const Point& p, const Point& a, const Point& b, double eps) {
    double abx = b.x - a.x, aby = b.y - a.y;
    double lenSq = abx * abx + aby * aby;
    if (lenSq < eps * eps) {
        return Point::distance(p, a) < eps;
    }

    double len = std::sqrt(lenSq);
    double apx = p.x - a.x, apy = p.y - a.y;

    double cross = abx * apy - aby * apx;
    if (std::abs(cross) / len >= eps) {
        return false;
    }

    double dot = apx * abx + apy * aby;
    return dot >= -eps * len && dot <= lenSq + eps * len;
}
} // namespace

Polygon::Polygon(int n)
    : verticesCount(n), vertices(nullptr), polygonId(nextPolygonId++) {
    if (n < 3) {
        throw std::invalid_argument("Polygon must have at least 3 vertices");
    }
    vertices = new Point[verticesCount];
    for (int i = 0; i < verticesCount; ++i) {
        double a = 2.0 * pi * i / verticesCount;
        vertices[i] = Point(std::cos(a), std::sin(a));
    }
    polygonCount++;
}

Polygon::Polygon(const Point* v, int n)
    : verticesCount(n), vertices(nullptr), polygonId(nextPolygonId++) {
    if (v == nullptr || n < 3) {
        throw std::invalid_argument("Polygon requires a non-null array of at least 3 points");
    }
    vertices = new Point[verticesCount];
    for (int i = 0; i < verticesCount; ++i) {
        vertices[i] = v[i];
    }
    polygonCount++;
}

Polygon::Polygon(std::initializer_list<Point> list)
    : verticesCount(static_cast<int>(list.size())), vertices(nullptr), polygonId(nextPolygonId++) {
    if (verticesCount < 3) {
        throw std::invalid_argument("Polygon must have at least 3 vertices");
    }
    vertices = new Point[verticesCount];
    int i = 0;
    for (const Point& p : list) {
        vertices[i++] = p;
    }
    polygonCount++;
}

Polygon::Polygon(const Polygon& other)
    : Figure(other),
      verticesCount(other.verticesCount),
      vertices(new Point[other.verticesCount]),
      polygonId(nextPolygonId++) {
    for (int i = 0; i < verticesCount; ++i) {
        vertices[i] = other.vertices[i];
    }
    polygonCount++;
}

Polygon& Polygon::operator=(const Polygon& other) {
    if (this == &other) {
        return *this;
    }
    Point* nv = new Point[other.verticesCount];
    for (int i = 0; i < other.verticesCount; ++i) {
        nv[i] = other.vertices[i];
    }
    delete[] vertices;
    vertices = nv;
    verticesCount = other.verticesCount;
    Figure::operator=(other);
    return *this;
}

Polygon::~Polygon() {
    delete[] vertices;
    polygonCount--;
}

double Polygon::getPerimeter() const {
    double p = 0.0;
    for (int i = 0; i < verticesCount; ++i) {
        int next = (i + 1) % verticesCount;
        p += Point::distance(vertices[i], vertices[next]);
    }
    return p;
}

double Polygon::getSignedArea() const {
    double sum = 0.0;
    for (int i = 0; i < verticesCount; ++i) {
        int next = (i + 1) % verticesCount;
        sum += vertices[i].x * vertices[next].y - vertices[next].x * vertices[i].y;
    }
    return 0.5 * sum;
}

double Polygon::getArea() const {
    return std::abs(getSignedArea());
}

Point Polygon::getCentroid() const {
    double s = getSignedArea();
    if (std::abs(s) < eps) {
        double sx = 0.0, sy = 0.0;
        for (int i = 0; i < verticesCount; ++i) {
            sx += vertices[i].x;
            sy += vertices[i].y;
        }
        return Point(sx / verticesCount, sy / verticesCount);
    }

    double cx = 0.0, cy = 0.0;
    for (int i = 0; i < verticesCount; ++i) {
        int next = (i + 1) % verticesCount;
        double cross = vertices[i].x * vertices[next].y - vertices[next].x * vertices[i].y;
        cx += (vertices[i].x + vertices[next].x) * cross;
        cy += (vertices[i].y + vertices[next].y) * cross;
    }
    double k = 1.0 / (6.0 * s);
    return Point(cx * k, cy * k);
}

int Polygon::getVerticesCount() const { return verticesCount; }

double Polygon::getSideLength(int index) const {
    if (index < 0 || index >= verticesCount) {
        throw std::out_of_range("Polygon::getSideLength: index out of range");
    }
    return Point::distance(vertices[index], vertices[(index + 1) % verticesCount]);
}

double Polygon::getAngle(int index) const {
    if (index < 0 || index >= verticesCount) {
        throw std::out_of_range("Polygon::getAngle: index out of range");
    }
    int n = verticesCount;
    const Point& prev = vertices[(index - 1 + n) % n];
    const Point& curr = vertices[index];
    const Point& next = vertices[(index + 1) % n];
    return Point::getAngle(prev, curr, next);
}

bool Polygon::isConvex() const {
    int sign = 0;
    double turn = 0.0;
    int n = verticesCount;

    for (int i = 0; i < n; ++i) {
        const Point& prev = vertices[(i - 1 + n) % n];
        const Point& curr = vertices[i];
        const Point& next = vertices[(i + 1) % n];

        Point e1 = curr - prev;
        Point e2 = next - curr;
        if (e1.x * e1.x + e1.y * e1.y < eps * eps ||
            e2.x * e2.x + e2.y * e2.y < eps * eps) {
            return false;
        }

        double cross = e1.x * e2.y - e1.y * e2.x;
        double dot = e1.x * e2.x + e1.y * e2.y;

        if (std::abs(cross) <= eps && dot < 0.0) {
            return false;
        }

        if (std::abs(cross) > eps) {
            int curSign = (cross > 0.0) ? 1 : -1;
            if (sign == 0) {
                sign = curSign;
            } else if (sign != curSign) {
                return false;
            }
        }
        turn += std::atan2(cross, dot);
    }

    return sign != 0 && std::abs(std::abs(turn) - 2.0 * pi) < 1e-4;
}

void Polygon::moveBy(double dx, double dy) {
    for (int i = 0; i < verticesCount; ++i) {
        vertices[i].moveBy(dx, dy);
    }
}

void Polygon::moveTo(const Point& other) {
    Point c = getCentroid();
    moveBy(other.x - c.x, other.y - c.y);
}

bool Polygon::onBoundary(const Point& a) const {
    for (int i = 0; i < verticesCount; ++i) {
        int next = (i + 1) % verticesCount;
        if (onSegment(a, vertices[i], vertices[next], eps)) {
            return true;
        }
    }
    return false;
}

bool Polygon::inArea(const Point& a) const {
    if (onBoundary(a)) {
        return false;
    }

    bool inside = false;
    for (int i = 0; i < verticesCount; ++i) {
        const Point& p1 = vertices[i];
        const Point& p2 = vertices[(i + 1) % verticesCount];

        if ((p1.y > a.y) != (p2.y > a.y)) {
            double xInt = p1.x + (a.y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y);
            if (a.x < xInt) {
                inside = !inside;
            }
        }
    }
    return inside;
}

const Point& Polygon::operator[](int index) const {
    if (index < 0 || index >= verticesCount) {
        throw std::out_of_range("Polygon::operator[]: index out of range");
    }
    return vertices[index];
}

int Polygon::getPolygonCount() { return polygonCount; }
int Polygon::getPolygonId() const { return polygonId; }
