#include "Square.h"

Square::Square(double side)
    : m_side(side)
{
}

double Square::area() const
{
    return m_side * m_side;
}

double Square::perimeter() const
{
    return 4.0 * m_side;
}

std::string Square::name() const
{
    return "正方形";
}

std::string Square::params() const
{
    return "边长 = " + formatNumber(m_side);
}

std::string Square::formulaHint() const
{
    return "正方形：面积 = 边长 × 边长；周长 = 4 × 边长";
}

Shape* Square::clone() const
{
    return new Square(*this);
}
