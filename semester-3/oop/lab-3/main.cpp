#include "Circle.h"
#include "Ellipse.h"
#include "Parallelogram.h"
#include "Polygon.h"
#include "Triangle.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
int passedChecks = 0;
int failedChecks = 0;

void check(bool condition, const std::string& description) {
    if (condition) {
        passedChecks++;
    } else {
        failedChecks++;
        std::cerr << "[FAIL] " << description << '\n';
    }
}

void checkNear(double actual, double expected, double tol, const std::string& description) {
    if (std::abs(actual - expected) <= tol) {
        passedChecks++;
    } else {
        failedChecks++;
        std::cerr << "[FAIL] " << description
                  << " (actual=" << actual << ", expected=" << expected << ")\n";
    }
}

template <typename ExceptionType, typename Func>
void checkThrows(Func&& fn, const std::string& description) {
    try {
        fn();
        failedChecks++;
        std::cerr << "[FAIL] Expected exception: " << description << '\n';
    } catch (const ExceptionType&) {
        passedChecks++;
    } catch (...) {
        failedChecks++;
        std::cerr << "[FAIL] Unexpected exception type: " << description << '\n';
    }
}

void testPoint() {
    std::cout << "--- Testing Point ---\n";
    {
        Point a(1.0, 2.0);
        Point b(4.0, 6.0);

        check(Point::getPointCount() == 2, "Point count == 2");
        checkNear(Point::distance(a, b), 5.0, 1e-9, "Point::distance(3-4-5 triangle)");
        checkNear(a.distanceTo(b), 5.0, 1e-9, "Point::distanceTo");
        check(Point::findMidPoint(a, b) == Point(2.5, 4.0), "Point::findMidPoint");
        check(a.findMidPointTo(b) == Point(2.5, 4.0), "Point::findMidPointTo");

        check((a + b) == Point(5.0, 8.0), "Point operator+");
        check((b - a) == Point(3.0, 4.0), "Point operator-");
        check((a * 2.0) == Point(2.0, 4.0), "Point operator*");
        check((b / 2.0) == Point(2.0, 3.0), "Point operator/");
        check(a != b, "Point operator!=");

        Point c = a;
        c += b;
        check(c == Point(5.0, 8.0), "Point operator+=");
        c -= b;
        check(c == a, "Point operator-=");
        c *= 3.0;
        check(c == Point(3.0, 6.0), "Point operator*=");
        c /= 3.0;
        check(c == a, "Point operator/=");

        c.moveBy(2.0, -1.0);
        check(c == Point(3.0, 1.0), "Point::moveBy");
        c.moveTo(10.0, 20.0);
        check(c == Point(10.0, 20.0), "Point::moveTo(x, y)");
        c.moveTo(b);
        check(c == b, "Point::moveTo(Point)");
        c.moveToOrigin();
        check(c == Point(0.0, 0.0), "Point::moveToOrigin");

        checkNear(Point::getAngle(Point(1, 0), Point(0, 0), Point(0, 1)),
                  Figure::pi / 2.0, 1e-9, "Point::getAngle 90 deg");
        checkNear(Point::getAngle(Point(-1, 0), Point(0, 0), Point(1, 0)),
                  Figure::pi, 1e-9, "Point::getAngle 180 deg");
        checkNear(Point::getAngle(Point(2, 0), Point(0, 0), Point(5, 0)),
                  0.0, 1e-9, "Point::getAngle 0 deg");
        checkNear(Point::getAngle(Point(1, 0), Point(0, 0), Point(0.5, std::sqrt(3.0) / 2.0)),
                  Figure::pi / 3.0, 1e-9, "Point::getAngle 60 deg");

        checkThrows<std::invalid_argument>([&]() { (void)(a / 0.0); }, "Point / 0 throws");
        checkThrows<std::invalid_argument>([&]() { c /= 0.0; }, "Point /= 0 throws");
        checkThrows<std::invalid_argument>(
            []() { (void)Point::getAngle(Point(0, 0), Point(0, 0), Point(1, 0)); },
            "Point::getAngle degenerate throws");
    }
    check(Point::getPointCount() == 0, "Point count returns to 0 after scope");
}

void testCircle() {
    std::cout << "--- Testing Circle ---\n";
    {
        Circle cDef;
        Circle cXY(1.0, 2.0);
        Circle cR(4.0);
        Circle cXYR(1.0, 2.0, 5.0);
        Circle cPt(Point(3.0, 4.0));
        Circle c(Point(1.0, 2.0), 5.0);

        check(cDef.getCentre() == Point(0, 0) && std::abs(cDef.getBigRadius() - 10.0) < 1e-9, "Circle()");
        check(cXY.getCentre() == Point(1, 2) && std::abs(cXY.getBigRadius() - 10.0) < 1e-9, "Circle(x, y)");
        check(cR.getCentre() == Point(0, 0) && std::abs(cR.getBigRadius() - 4.0) < 1e-9, "Circle(r)");
        check(cXYR.getCentre() == Point(1, 2) && std::abs(cXYR.getBigRadius() - 5.0) < 1e-9, "Circle(x, y, r)");
        check(cPt.getCentre() == Point(3, 4) && std::abs(cPt.getBigRadius() - 10.0) < 1e-9, "Circle(Point)");
        checkNear(c.getSmallRadius(), 5.0, 1e-9, "Circle small == big radius");
        checkNear(c.getArea(), Figure::pi * 25.0, 1e-9, "Circle::getArea");
        checkNear(c.getPerimeter(), 2.0 * Figure::pi * 5.0, 1e-9, "Circle::getPerimeter");

        // Обе перегрузки (Point и double, double — проверка using Figure::...)
        check(c.inArea(Point(1.0, 2.0)), "Circle centre inArea(Point)");
        check(c.inArea(4.0, 5.0), "Circle point inArea(x, y)");
        check(!c.onBoundary(1.0, 2.0), "Circle centre !onBoundary");

        check(c.onBoundary(Point(6.0, 2.0)), "Circle boundary onBoundary(Point)");
        check(c.onBoundary(1.0, 7.0), "Circle boundary onBoundary(x, y)");
        check(!c.inArea(Point(6.0, 2.0)), "Circle boundary !inArea");
        check(!c.inArea(10.0, 10.0) && !c.onBoundary(10.0, 10.0), "Circle outside point");

        c.moveBy(2.0, -2.0);
        check(c.getCentre() == Point(3.0, 0.0), "Circle::moveBy");
        c.moveTo(Point(-1.0, -1.0));
        check(c.getCentre() == Point(-1.0, -1.0), "Circle::moveTo(Point)");
        c.moveTo(0.0, 0.0);
        check(c.getCentre() == Point(0.0, 0.0), "Circle::moveTo(x, y)");

        Circle copy = c;
        check(copy.getCircleId() != c.getCircleId(), "Circle copy unique circleId");
        check(copy.getCurveId() != c.getCurveId(), "Circle copy unique curveId");
        check(copy.getFigureId() != c.getFigureId(), "Circle copy unique figureId");
        check(Circle::getCircleCount() == 7, "Circle count == 7");

        int oldCopyId = copy.getCircleId();
        copy = cDef;
        check(copy.getCircleId() == oldCopyId, "Circle operator= preserves circleId");
        checkNear(copy.getBigRadius(), 10.0, 1e-9, "Circle operator= copies radius");
        check(Circle::getCircleCount() == 7, "Circle count unchanged after operator=");

        checkThrows<std::invalid_argument>([]() { Circle bad(0.0); }, "Circle r=0 throws");
        checkThrows<std::invalid_argument>([]() { Circle bad(-3.0); }, "Circle r<0 throws");
    }
    check(Circle::getCircleCount() == 0, "Circle count returns to 0");
    check(Curve::getCurveCount() == 0, "Curve count returns to 0");
    check(Figure::getFigureCount() == 0, "Figure count returns to 0");
}

void testEllipse() {
    std::cout << "--- Testing Ellipse ---\n";
    {
        Ellipse eDef;
        check(eDef.getCentre() == Point(0, 0), "Ellipse() centre");
        checkNear(eDef.getBigRadius(), 10.0, 1e-9, "Ellipse() br");
        checkNear(eDef.getSmallRadius(), 5.0, 1e-9, "Ellipse() sr");

        Ellipse eHalf(Point(2, 3), 8.0);
        checkNear(eHalf.getSmallRadius(), 4.0, 1e-9, "Ellipse(c, br) sr == br/2");

        Ellipse e(Point(0.0, 0.0), 5.0, 3.0);
        checkNear(e.getBigRadius(), 5.0, 1e-9, "Ellipse big radius");
        checkNear(e.getSmallRadius(), 3.0, 1e-9, "Ellipse small radius");
        checkNear(e.getArea(), Figure::pi * 15.0, 1e-9, "Ellipse::getArea");
        checkNear(e.getPerimeter(), 25.52699886, 1e-4, "Ellipse::getPerimeter (Ramanujan)");
        check(!e.isCircle(), "Ellipse(5,3) !isCircle");
        check(e.getFirstFocus() == Point(4.0, 0.0), "Ellipse first focus");
        check(e.getSecondFocus() == Point(-4.0, 0.0), "Ellipse second focus");

        check(e.inArea(0.0, 0.0), "Ellipse centre inArea(x, y)");
        check(e.onBoundary(5.0, 0.0), "Ellipse vertex onBoundary(x, y)");
        check(e.onBoundary(Point(0.0, 3.0)), "Ellipse co-vertex onBoundary(Point)");
        check(!e.inArea(5.0, 0.0), "Ellipse boundary !inArea");
        check(!e.inArea(4.0, 3.0) && !e.onBoundary(4.0, 3.0), "Ellipse outside point");

        // Эллипс по фокусам: F1=(0, 4), F2=(0, -4), br=5 -> b=3
        Ellipse ef(Point(0.0, 4.0), Point(0.0, -4.0), 5.0);
        check(ef.getCentre() == Point(0.0, 0.0), "Focus ellipse centre");
        checkNear(ef.getSmallRadius(), 3.0, 1e-9, "Focus ellipse small radius");
        check(ef.getFirstFocus() == Point(0.0, 4.0), "Focus ellipse F1 round-trip");
        check(ef.getSecondFocus() == Point(0.0, -4.0), "Focus ellipse F2 round-trip");
        check(ef.onBoundary(0.0, 5.0), "Focus vertical ellipse top vertex onBoundary");
        check(ef.onBoundary(3.0, 0.0), "Focus vertical ellipse side vertex onBoundary");

        // Перестановка br < sr с сохранением ориентации
        Ellipse eSwapped(Point(0.0, 0.0), 2.0, 5.0, 0.0);
        checkNear(eSwapped.getBigRadius(), 5.0, 1e-9, "Swapped ellipse bigRadius");
        checkNear(eSwapped.getSmallRadius(), 2.0, 1e-9, "Swapped ellipse smallRadius");
        check(eSwapped.onBoundary(0.0, 5.0), "Swapped ellipse vertical (0, 5) onBoundary");
        check(eSwapped.onBoundary(2.0, 0.0), "Swapped ellipse horizontal (2, 0) onBoundary");

        // Повёрнутый на 45° эллипс
        Ellipse eRot(Point(1.0, 1.0), 4.0, 2.0, Figure::pi / 4.0);
        double d = 4.0 / std::sqrt(2.0);
        check(eRot.onBoundary(1.0 + d, 1.0 + d), "Rotated 45 deg ellipse vertex onBoundary");
        check(eRot.inArea(1.0, 1.0), "Rotated ellipse centre inArea");
        eRot.moveTo(5.0, 6.0);
        check(eRot.getCentre() == Point(5.0, 6.0), "Ellipse::moveTo(x, y)");

        Ellipse eCircle(4.0, 4.0);
        check(eCircle.isCircle(), "Ellipse(4,4) isCircle");
        checkNear(eCircle.getPerimeter(), 2.0 * Figure::pi * 4.0, 1e-9, "Circle-like Ellipse perimeter");

        Ellipse eCopy = e;
        check(eCopy.getEllipseId() != e.getEllipseId(), "Ellipse copy unique ellipseId");
        check(Ellipse::getEllipseCount() == 8, "Ellipse count == 8");

        checkThrows<std::invalid_argument>([]() { Ellipse bad(0.0, 3.0); }, "Ellipse br=0 throws");
        checkThrows<std::invalid_argument>([]() { Ellipse bad(5.0, -1.0); }, "Ellipse sr<0 throws");
        checkThrows<std::invalid_argument>(
            []() { Ellipse bad(Point(0, 0), Point(10, 0), 5.0); },
            "Ellipse br == c throws");
        checkThrows<std::invalid_argument>(
            []() { Ellipse bad(Point(0, 0), Point(10, 0), 3.0); },
            "Ellipse br < c throws");
    }
    check(Ellipse::getEllipseCount() == 0, "Ellipse count returns to 0");
    check(Curve::getCurveCount() == 0, "Curve count returns to 0");
    check(Figure::getFigureCount() == 0, "Figure count returns to 0");
}

void testPolygon() {
    std::cout << "--- Testing Polygon ---\n";
    {
        Polygon regTri;
        check(regTri.getVerticesCount() == 3, "Default Polygon has 3 vertices");
        check(regTri.isConvex(), "Regular triangle isConvex");
        check(regTri.getCentroid() == Point(0.0, 0.0), "Regular triangle centroid at origin");
        checkNear(regTri.getAngle(0), Figure::pi / 3.0, 1e-7, "Regular triangle angle == 60 deg");

        Polygon regSq(4);
        checkNear(regSq.getArea(), 2.0, 1e-9, "Regular 4-gon area == 2");
        checkNear(regSq.getPerimeter(), 4.0 * std::sqrt(2.0), 1e-9, "Regular 4-gon perimeter");
        checkNear(regSq.getAngle(1), Figure::pi / 2.0, 1e-9, "Regular 4-gon angle == 90 deg");

        Point triPts[] = {Point(0, 0), Point(3, 0), Point(0, 4)};
        Polygon tri(triPts, 3);
        checkNear(tri.getSignedArea(), 6.0, 1e-9, "CCW triangle signed area == +6");
        checkNear(tri.getArea(), 6.0, 1e-9, "Triangle area == 6");
        checkNear(tri.getPerimeter(), 12.0, 1e-9, "Triangle perimeter == 12");
        check(tri.getCentroid() == Point(1.0, 4.0 / 3.0), "Triangle centroid == (1, 4/3)");
        checkNear(tri.getAngle(0), Figure::pi / 2.0, 1e-9, "Right triangle angle at (0,0) == 90 deg");
        checkNear(tri.getSideLength(0), 3.0, 1e-9, "Triangle side 0 == 3");
        checkNear(tri.getSideLength(1), 5.0, 1e-9, "Triangle side 1 == 5");
        check(tri[2] == Point(0, 4), "Polygon operator[]");

        Polygon triCW = {Point(0, 0), Point(0, 4), Point(3, 0)};
        checkNear(triCW.getSignedArea(), -6.0, 1e-9, "CW triangle signed area == -6");
        checkNear(triCW.getArea(), 6.0, 1e-9, "CW triangle abs area == 6");
        check(triCW.isConvex(), "CW triangle isConvex");

        // Невыпуклый Г-образный многоугольник
        Polygon lShape = {
            Point(0, 0), Point(4, 0), Point(4, 2),
            Point(2, 2), Point(2, 4), Point(0, 4)
        };
        check(!lShape.isConvex(), "L-shape is NOT convex");
        checkNear(lShape.getArea(), 12.0, 1e-9, "L-shape area == 12");
        checkNear(lShape.getPerimeter(), 16.0, 1e-9, "L-shape perimeter == 16");
        check(lShape.getCentroid() == Point(5.0 / 3.0, 5.0 / 3.0), "L-shape area centroid");

        check(lShape.inArea(1.0, 1.0), "L-shape inner corner inArea(x, y)");
        check(lShape.inArea(Point(3.0, 1.0)), "L-shape right arm inArea(Point)");
        check(lShape.inArea(1.0, 3.0), "L-shape top arm inArea");
        check(!lShape.inArea(3.0, 3.0), "L-shape concave cutout !inArea");
        check(!lShape.onBoundary(3.0, 3.0), "L-shape concave cutout !onBoundary");
        check(lShape.onBoundary(2.0, 2.0), "L-shape reflex vertex onBoundary(x, y)");
        check(!lShape.inArea(2.0, 2.0), "L-shape reflex vertex !inArea");
        check(lShape.onBoundary(Point(2.0, 0.0)), "L-shape bottom edge onBoundary(Point)");
        check(lShape.inArea(1.0, 2.0), "L-shape ray through vertex (1,2) inArea");
        check(!lShape.inArea(-1.0, 2.0), "L-shape ray through vertex (-1,2) !inArea");

        // Самопересекающаяся пентаграмма не выпукла
        Polygon star = {
            Point(std::cos(0 * 4 * Figure::pi / 5), std::sin(0 * 4 * Figure::pi / 5)),
            Point(std::cos(1 * 4 * Figure::pi / 5), std::sin(1 * 4 * Figure::pi / 5)),
            Point(std::cos(2 * 4 * Figure::pi / 5), std::sin(2 * 4 * Figure::pi / 5)),
            Point(std::cos(3 * 4 * Figure::pi / 5), std::sin(3 * 4 * Figure::pi / 5)),
            Point(std::cos(4 * 4 * Figure::pi / 5), std::sin(4 * 4 * Figure::pi / 5))
        };
        check(!star.isConvex(), "Self-intersecting star is NOT convex");

        tri.moveBy(10.0, 5.0);
        check(tri[0] == Point(10.0, 5.0), "Polygon::moveBy shifts vertices");
        checkNear(tri.getArea(), 6.0, 1e-9, "Polygon::moveBy preserves area");

        tri.moveTo(0.0, 0.0);
        check(tri.getCentroid() == Point(0.0, 0.0), "Polygon::moveTo(x, y) moves centroid to origin");
        tri.moveTo(Point(2.0, 3.0));
        check(tri.getCentroid() == Point(2.0, 3.0), "Polygon::moveTo(Point) moves centroid");
        checkNear(tri.getArea(), 6.0, 1e-9, "Polygon::moveTo preserves area");

        Polygon triCopy(tri);
        check(triCopy.getPolygonId() != tri.getPolygonId(), "Polygon copy unique polygonId");
        tri.moveBy(100.0, 100.0);
        check(triCopy.getCentroid() == Point(2.0, 3.0), "Polygon deep copy independent");

        int oldId = triCopy.getPolygonId();
        triCopy = lShape;
        check(triCopy.getPolygonId() == oldId, "Polygon operator= preserves polygonId");
        check(triCopy.getVerticesCount() == 6, "Polygon operator= updates verticesCount");
        checkNear(triCopy.getArea(), 12.0, 1e-9, "Polygon operator= copies vertices");

        Polygon& selfRef = triCopy;
        triCopy = selfRef;
        check(triCopy.getVerticesCount() == 6 && std::abs(triCopy.getArea() - 12.0) < 1e-9,
              "Polygon self-assignment safe");

        checkThrows<std::invalid_argument>([]() { Polygon bad(2); }, "Polygon(2) throws");
        checkThrows<std::invalid_argument>([]() { Polygon bad(nullptr, 4); }, "Polygon(nullptr, 4) throws");
        checkThrows<std::invalid_argument>([]() { Polygon bad = {Point(0, 0), Point(1, 1)}; }, "Polygon 2-pt init_list throws");
        checkThrows<std::out_of_range>([&]() { (void)tri[-1]; }, "Polygon[-1] throws");
        checkThrows<std::out_of_range>([&]() { (void)tri[3]; }, "Polygon[3] throws");
        checkThrows<std::out_of_range>([&]() { (void)tri.getAngle(5); }, "Polygon::getAngle out_of_range throws");
    }
    check(Polygon::getPolygonCount() == 0, "Polygon count returns to 0");
    check(Figure::getFigureCount() == 0, "Figure count returns to 0");
}

void testTriangle() {
    std::cout << "--- Testing Triangle ---\n";
    {
        Triangle tDef;
        check(tDef.getVerticesCount() == 3, "Default Triangle has 3 vertices");
        check(tDef.isEquilateral(), "Default Triangle isEquilateral");
        check(tDef.isIsosceles(), "Default Triangle isIsosceles");
        check(!tDef.isRightAngled(), "Default Triangle !isRightAngled");
        check(tDef.getType() == "Equilateral", "Default Triangle type == Equilateral");

        // Прямоугольный разносторонний треугольник 3-4-5
        Triangle tRight(Point(0, 0), Point(3, 0), Point(0, 4));
        check(tRight.getV1() == Point(0, 0) && tRight.getV2() == Point(3, 0) && tRight.getV3() == Point(0, 4),
              "Triangle getV1/V2/V3");
        checkNear(tRight.getSideA(), 3.0, 1e-9, "Triangle sideA == 3");
        checkNear(tRight.getSideB(), 5.0, 1e-9, "Triangle sideB == 5");
        checkNear(tRight.getSideC(), 4.0, 1e-9, "Triangle sideC == 4");
        checkNear(tRight.getArea(), 6.0, 1e-9, "Triangle area == 6");
        checkNear(tRight.getPerimeter(), 12.0, 1e-9, "Triangle perimeter == 12");
        check(tRight.isRightAngled(), "3-4-5 Triangle isRightAngled");
        check(!tRight.isIsosceles(), "3-4-5 Triangle !isIsosceles");
        check(tRight.getType() == "Scalene", "3-4-5 Triangle type == Scalene");
        checkNear(tRight.getInradius(), 1.0, 1e-9, "3-4-5 Triangle inradius == 1");
        checkNear(tRight.getCircumradius(), 2.5, 1e-9, "3-4-5 Triangle circumradius == 2.5");
        check(tRight.inArea(1.0, 1.0), "Triangle inArea(x, y) inherited via Polygon");
        check(tRight.onBoundary(1.5, 0.0), "Triangle onBoundary(x, y) inherited via Polygon");

        // Равнобедренный треугольник из 6 координат
        Triangle tIso(0, 0, 4, 0, 2, 5);
        check(tIso.isIsosceles() && !tIso.isEquilateral(), "Isosceles triangle checks");
        check(tIso.getType() == "Isosceles", "Isosceles type");

        // Копирование и уникальные ID
        Triangle tCopy(tRight);
        check(tCopy.getTriangleId() != tRight.getTriangleId(), "Triangle copy unique triangleId");
        check(tCopy.getPolygonId() != tRight.getPolygonId(), "Triangle copy unique polygonId");
        check(Triangle::getTriangleCount() == 4, "Triangle count == 4");

        int oldId = tCopy.getTriangleId();
        tCopy = tIso;
        check(tCopy.getTriangleId() == oldId, "Triangle operator= preserves triangleId");
        check(tCopy.getType() == "Isosceles", "Triangle operator= copies geometry");

        // Валидация вырожденного треугольника (точки на одной прямой)
        check(!Triangle::isValidTriangle(Point(0, 0), Point(1, 1), Point(2, 2)), "Collinear points invalid");
        checkThrows<std::invalid_argument>(
            []() { Triangle bad(Point(0, 0), Point(2, 2), Point(4, 4)); },
            "Collinear Triangle throws");
        check(Triangle::getTriangleCount() == 4, "Failed Triangle ctor does not leak count");
    }
    check(Triangle::getTriangleCount() == 0, "Triangle count returns to 0");
    check(Polygon::getPolygonCount() == 0, "Polygon count returns to 0 after Triangle scope");
    check(Figure::getFigureCount() == 0, "Figure count returns to 0 after Triangle scope");
}

void testParallelogram() {
    std::cout << "--- Testing Parallelogram & Factories ---\n";
    {
        // Обычный параллелограмм: (0,0)-(4,0)-(5,3)-(1,3), площадь 12, высота к A = 3
        Parallelogram pDef;
        check(pDef.getVerticesCount() == 4, "Parallelogram has 4 vertices");
        check(pDef[3] == Point(1, 3), "Parallelogram 4th vertex computed accurately");
        checkNear(pDef.getSideA(), 4.0, 1e-9, "Parallelogram sideA == 4");
        checkNear(pDef.getSideB(), std::sqrt(10.0), 1e-9, "Parallelogram sideB == sqrt(10)");
        checkNear(pDef.getArea(), 12.0, 1e-9, "Parallelogram area == 12");
        checkNear(pDef.getHeightA(), 3.0, 1e-9, "Parallelogram heightA == 3");
        checkNear(pDef.getHeightB(), 12.0 / std::sqrt(10.0), 1e-9, "Parallelogram heightB");
        check(!pDef.isRectangle() && !pDef.isRhombus() && !pDef.isSquare(), "General parallelogram predicates");
        check(pDef.inArea(2.5, 1.5), "Parallelogram inArea(x, y)");
        check(pDef.onBoundary(2.0, 0.0), "Parallelogram onBoundary(x, y)");

        // Конструктор из 4 точек
        Parallelogram p4(Point(0, 0), Point(4, 0), Point(5, 3), Point(1, 3));
        checkNear(p4.getArea(), 12.0, 1e-9, "Parallelogram 4-point ctor area");

        // Конструктор из стороны, стороны и угла
        Parallelogram pAngle(Point(0, 0), 5.0, 4.0, Figure::pi / 6.0);
        checkNear(pAngle.getArea(), 5.0 * 4.0 * 0.5, 1e-9, "Parallelogram(origin,a,b,angle) area");
        checkNear(pAngle.getAngle(0), Figure::pi / 6.0, 1e-7, "Parallelogram(origin,a,b,angle) angle");

        // --- Фабрика createRectangle ---
        Parallelogram rect1 = Parallelogram::createRectangle(4.0, 3.0);
        check(rect1.isRectangle() && !rect1.isRhombus() && !rect1.isSquare(), "createRectangle(4,3) predicates");
        checkNear(rect1.getArea(), 12.0, 1e-9, "createRectangle area == 12");
        checkNear(rect1.getPerimeter(), 14.0, 1e-9, "createRectangle perimeter == 14");
        checkNear(rect1.getDiagonal1(), 5.0, 1e-9, "createRectangle diagonal1 == 5");
        checkNear(rect1.getDiagonal2(), 5.0, 1e-9, "createRectangle diagonal2 == 5");

        Parallelogram rect3 = Parallelogram::createRectangle(Point(0, 0), Point(4, 0), Point(4, 3));
        check(rect3.isRectangle() && rect3[3] == Point(0, 3), "createRectangle(3 pts)");

        Parallelogram rect4 = Parallelogram::createRectangle(Point(0, 0), Point(4, 0), Point(4, 3), Point(0, 3));
        check(rect4.isRectangle() && std::abs(rect4.getArea() - 12.0) < 1e-9, "createRectangle(4 pts)");

        // --- Фабрика createRhombus ---
        Parallelogram rhomb1 = Parallelogram::createRhombus(5.0, Figure::pi / 3.0);
        check(rhomb1.isRhombus() && !rhomb1.isRectangle() && !rhomb1.isSquare(), "createRhombus(5, 60deg) predicates");
        checkNear(rhomb1.getArea(), 25.0 * std::sqrt(3.0) / 2.0, 1e-9, "createRhombus area");
        checkNear(rhomb1.getPerimeter(), 20.0, 1e-9, "createRhombus perimeter == 20");
        // Площадь ромба == d1 * d2 / 2
        checkNear(0.5 * rhomb1.getDiagonal1() * rhomb1.getDiagonal2(), rhomb1.getArea(), 1e-9, "Rhombus area via diagonals");

        // Ромб через 3 и 4 точки (диагонали 6 и 8 -> сторона 5, площадь 24)
        Parallelogram rhomb3 = Parallelogram::createRhombus(Point(0, 4), Point(3, 0), Point(0, -4));
        check(rhomb3.isRhombus() && rhomb3[3] == Point(-3, 0), "createRhombus(3 pts)");
        checkNear(rhomb3.getArea(), 24.0, 1e-9, "createRhombus(3 pts) area == 24");

        Parallelogram rhomb4 = Parallelogram::createRhombus(Point(0, 4), Point(3, 0), Point(0, -4), Point(-3, 0));
        check(rhomb4.isRhombus() && std::abs(rhomb4.getSideA() - 5.0) < 1e-9, "createRhombus(4 pts)");

        // --- Фабрика createSquare ---
        Parallelogram sq1 = Parallelogram::createSquare(4.0, Point(1, 1), Figure::pi / 4.0);
        check(sq1.isSquare() && sq1.isRectangle() && sq1.isRhombus(), "createSquare rotated predicates");
        checkNear(sq1.getArea(), 16.0, 1e-9, "createSquare area == 16");
        checkNear(sq1.getPerimeter(), 16.0, 1e-9, "createSquare perimeter == 16");
        checkNear(sq1.getDiagonal1(), 4.0 * std::sqrt(2.0), 1e-9, "createSquare diagonal");

        Parallelogram sq3 = Parallelogram::createSquare(Point(0, 0), Point(3, 0), Point(3, 3));
        check(sq3.isSquare() && sq3[3] == Point(0, 3), "createSquare(3 pts)");

        Parallelogram sq4 = Parallelogram::createSquare(Point(0, 0), Point(3, 0), Point(3, 3), Point(0, 3));
        check(sq4.isSquare() && std::abs(sq4.getArea() - 9.0) < 1e-9, "createSquare(4 pts)");

        // Копирование и ID
        Parallelogram sqCopy(sq1);
        check(sqCopy.getParallelogramId() != sq1.getParallelogramId(), "Parallelogram copy unique ID");
        int countBeforeErrors = Parallelogram::getParallelogramCount();

        // Валидация плохих данных в конструкторах и фабриках (должны бросать исключение ДО создания)
        check(!Parallelogram::isValidParallelogram(Point(0, 0), Point(4, 0), Point(4, 3), Point(1, 3)),
              "Trapezoid fails isValidParallelogram");
        checkThrows<std::invalid_argument>(
            []() { Parallelogram bad(Point(0, 0), Point(4, 0), Point(4, 3), Point(1, 3)); },
            "Non-parallelogram 4 pts throws");
        checkThrows<std::invalid_argument>(
            []() { Parallelogram bad(Point(0, 0), Point(2, 0), Point(5, 0)); },
            "Collinear 3 pts Parallelogram throws");
        checkThrows<std::invalid_argument>(
            []() { (void)Parallelogram::createRectangle(Point(0, 0), Point(4, 0), Point(5, 3)); },
            "Skewed points fail createRectangle");
        checkThrows<std::invalid_argument>(
            []() { (void)Parallelogram::createRectangle(-2.0, 3.0); },
            "Negative side fails createRectangle");
        checkThrows<std::invalid_argument>(
            []() { (void)Parallelogram::createRhombus(Point(0, 0), Point(4, 0), Point(4, 3)); },
            "Non-equal sides fail createRhombus");
        checkThrows<std::invalid_argument>(
            []() { (void)Parallelogram::createRhombus(5.0, Figure::pi); },
            "Angle == pi fails createRhombus");
        checkThrows<std::invalid_argument>(
            []() { (void)Parallelogram::createSquare(Point(0, 0), Point(4, 0), Point(4, 3)); },
            "Non-square rectangle fails createSquare");
        checkThrows<std::invalid_argument>(
            []() { (void)Parallelogram::createSquare(Point(0, 4), Point(3, 0), Point(0, -4)); },
            "Non-square rhombus fails createSquare");
        checkThrows<std::invalid_argument>(
            []() { (void)Parallelogram::createSquare(0.0); },
            "Zero side fails createSquare");

        check(Parallelogram::getParallelogramCount() == countBeforeErrors,
              "Failed factory/ctor calls leave Parallelogram count untouched");
    }
    check(Parallelogram::getParallelogramCount() == 0, "Parallelogram count returns to 0");
    check(Polygon::getPolygonCount() == 0, "Polygon count returns to 0 after Parallelogram scope");
    check(Figure::getFigureCount() == 0, "Figure count returns to 0 after Parallelogram scope");
}

void testPolymorphism() {
    std::cout << "--- Testing Polymorphism (Figure*) ---\n";
    {
        std::vector<Figure*> figures;
        figures.push_back(new Circle(Point(0, 0), 3.0));
        figures.push_back(new Ellipse(Point(0, 0), 4.0, 2.0));
        figures.push_back(new Polygon({Point(-2, -2), Point(2, -2), Point(2, 2), Point(-2, 2)}));
        figures.push_back(new Triangle(Point(-3, -1), Point(3, -1), Point(0, 4)));
        figures.push_back(new Parallelogram(Parallelogram::createRectangle(4.0, 2.0, Point(-2, -1))));
        figures.push_back(new Parallelogram(Parallelogram::createRhombus(Point(0, 3), Point(2, 0), Point(0, -3))));
        figures.push_back(new Parallelogram(Parallelogram::createSquare(4.0, Point(-2, -2))));

        check(Figure::getFigureCount() == 7, "Polymorphic Figure count == 7");
        check(Curve::getCurveCount() == 2, "Polymorphic Curve count == 2");
        check(Polygon::getPolygonCount() == 5, "Polymorphic Polygon count == 5");
        check(Triangle::getTriangleCount() == 1, "Polymorphic Triangle count == 1");
        check(Parallelogram::getParallelogramCount() == 3, "Polymorphic Parallelogram count == 3");

        // Подсчёт частных видов через dynamic_cast (как обсуждалось в архитектуре без классов Rectangle/Square)
        int rectCount = 0, rhombCount = 0, sqCount = 0;
        double totalArea = 0.0;
        for (Figure* fig : figures) {
            check(fig->inArea(0.0, 0.0), "All figures contain origin via Figure*");
            totalArea += fig->getArea();
            fig->moveBy(10.0, 10.0);
            check(fig->inArea(10.0, 10.0), "All figures moved via Figure*");
            check(!fig->inArea(0.0, 0.0), "Origin no longer inside after moveBy");
            fig->moveTo(0.0, 0.0);
            check(fig->inArea(0.0, 0.0), "All figures moved back via moveTo(x, y)");

            if (auto* p = dynamic_cast<Parallelogram*>(fig)) {
                if (p->isRectangle()) rectCount++;
                if (p->isRhombus()) rhombCount++;
                if (p->isSquare()) sqCount++;
            }
        }

        // Квадрат является и прямоугольником, и ромбом
        check(rectCount == 2, "dynamic_cast counted 2 rectangles (rect + square)");
        check(rhombCount == 2, "dynamic_cast counted 2 rhombuses (rhomb + square)");
        check(sqCount == 1, "dynamic_cast counted 1 square");

        double expectedArea = Figure::pi * 9.0 + Figure::pi * 8.0 + 16.0 + 15.0 + 8.0 + 12.0 + 16.0;
        checkNear(totalArea, expectedArea, 1e-9, "Polymorphic total area sum");

        for (Figure* fig : figures) {
            delete fig;
        }
    }
    check(Figure::getFigureCount() == 0, "No Figure leaks after virtual delete");
    check(Curve::getCurveCount() == 0, "No Curve leaks after virtual delete");
    check(Circle::getCircleCount() == 0, "No Circle leaks after virtual delete");
    check(Ellipse::getEllipseCount() == 0, "No Ellipse leaks after virtual delete");
    check(Polygon::getPolygonCount() == 0, "No Polygon leaks after virtual delete");
    check(Triangle::getTriangleCount() == 0, "No Triangle leaks after virtual delete");
    check(Parallelogram::getParallelogramCount() == 0, "No Parallelogram leaks after virtual delete");
    check(Point::getPointCount() == 0, "No Point leaks after virtual delete");
}
} // namespace

int main() {
    testPoint();
    testCircle();
    testEllipse();
    testPolygon();
    testTriangle();
    testParallelogram();
    testPolymorphism();

    std::cout << "\n==============================\n";
    std::cout << "Passed: " << passedChecks << ", Failed: " << failedChecks << '\n';
    std::cout << "Live objects at exit -> "
              << "Figure=" << Figure::getFigureCount()
              << ", Curve=" << Curve::getCurveCount()
              << ", Circle=" << Circle::getCircleCount()
              << ", Ellipse=" << Ellipse::getEllipseCount()
              << ", Polygon=" << Polygon::getPolygonCount()
              << ", Triangle=" << Triangle::getTriangleCount()
              << ", Parallelogram=" << Parallelogram::getParallelogramCount()
              << ", Point=" << Point::getPointCount() << '\n';
    std::cout << "==============================\n";

    return failedChecks == 0 ? 0 : 1;
}
