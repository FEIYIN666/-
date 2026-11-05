#include "ShapeFactory.h"

#include "Circle.h"
#include "Rectangle.h"
#include "Square.h"
#include "Trapezoid.h"
#include "Triangle.h"

#include <cmath>
#include <istream>
#include <random>

namespace
{
// 文件可能被手工修改，读取时必须拒绝 nan、inf 等非有限值。
bool readFinite(std::istream& is, double& value)
{
    return static_cast<bool>(is >> value) && std::isfinite(value);
}

bool readPositive(std::istream& is, double& value)
{
    return readFinite(is, value) && value > 0.0;
}
} // namespace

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

// 实验六：根据文件中的类型标记恢复具体图形对象。
// 文件格式示例：Square 5、Circle 3、Triangle 3 4 5。
Shape* RandomShapeFactory::createFromStream(std::istream& is) const
{
    std::string tag;
    if (!(is >> tag))
    {
        return nullptr;
    }

    if (tag == "Square")
    {
        double side = 0.0;
        if (!readPositive(is, side))
        {
            return nullptr;
        }
        return new Square(side);
    }
    if (tag == "Rectangle")
    {
        double length = 0.0;
        double width = 0.0;
        if (!readPositive(is, length) || !readPositive(is, width))
        {
            return nullptr;
        }
        return new Rectangle(length, width);
    }
    if (tag == "Circle")
    {
        double radius = 0.0;
        if (!readPositive(is, radius))
        {
            return nullptr;
        }
        return new Circle(radius);
    }
    if (tag == "Triangle")
    {
        double a = 0.0;
        double b = 0.0;
        double c = 0.0;
        if (!readFinite(is, a) || !readFinite(is, b) || !readFinite(is, c))
        {
            return nullptr;
        }
        const Triangle triangle(a, b, c);
        if (!triangle.isValid())
        {
            return nullptr;
        }
        return new Triangle(a, b, c);
    }
    if (tag == "Trapezoid")
    {
        double topBase = 0.0;
        double bottomBase = 0.0;
        double height = 0.0;
        if (!readPositive(is, topBase) || !readPositive(is, bottomBase) ||
            !readPositive(is, height) || bottomBase <= topBase)
        {
            return nullptr;
        }
        return new Trapezoid(topBase, bottomBase, height);
    }

    return nullptr; // 未知类型，读取失败
}
