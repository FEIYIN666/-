#include "ShapeFactory.h"

#include "Circle.h"
#include "Rectangle.h"
#include "Square.h"
#include "Trapezoid.h"
#include "Triangle.h"

#include <random>

Shape* RandomShapeFactory::createRandom() const
{
    static std::mt19937 rng(static_cast<unsigned int>(std::random_device{}()));
    std::uniform_int_distribution<int> typeDist(0, 4); // 5 种图形
    std::uniform_int_distribution<int> lenDist(2, 10); // 边长/半径取 2~10 的整数，方便小学生口算
    std::uniform_int_distribution<int> bottomDeltaDist(1, 6);

    switch (typeDist(rng))
    {
    case 0:
        return new Square(lenDist(rng));
    case 1:
        return new Rectangle(lenDist(rng), lenDist(rng));
    case 2:
        return new Circle(lenDist(rng));
    case 3:
    {
        // 反复随机，直到三条边能构成三角形
        for (;;)
        {
            const int a = lenDist(rng);
            const int b = lenDist(rng);
            const int c = lenDist(rng);
            Triangle temp(a, b, c);
            if (temp.isValid())
            {
                return new Triangle(a, b, c);
            }
        }
    }
    default:
    {
        // 等腰梯形：下底 > 上底，高取 2~10
        const int top = lenDist(rng);
        const int bottom = top + bottomDeltaDist(rng);
        const int height = lenDist(rng);
        return new Trapezoid(top, bottom, height);
    }
    }
}
