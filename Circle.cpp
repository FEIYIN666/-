#include "Circle.h"

#include <cmath>

namespace
{
constexpr double kPi = 3.14159265358979323846;
} // namespace

Circle::Circle(double radius)
    : m_radius(radius)
{
}

double Circle::area() const
{
    return kPi * m_radius * m_radius;
}

double Circle::perimeter() const
{
    return 2.0 * kPi * m_radius;
}

std::string Circle::name() const
{
    return "圆形";
}

std::string Circle::params() const
{
    return "半径 = " + formatNumber(m_radius);
}

std::string Circle::formulaHint() const
{
    return "圆形：面积 = π × 半径 × 半径；周长 = 2 × π × 半径（π 取 3.14）";
}

Shape* Circle::clone() const
{
    return new Circle(*this);
}
