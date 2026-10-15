#include "Rectangle.h"

Rectangle::Rectangle(double length, double width)
    : m_length(length), m_width(width)
{
}

double Rectangle::area() const
{
    return m_length * m_width;
}

double Rectangle::perimeter() const
{
    return 2.0 * (m_length + m_width);
}

std::string Rectangle::name() const
{
    return "长方形";
}

std::string Rectangle::params() const
{
    return "长 = " + formatNumber(m_length) + "，宽 = " + formatNumber(m_width);
}

std::string Rectangle::formulaHint() const
{
    return "长方形：面积 = 长 × 宽；周长 = 2 × (长 + 宽)";
}

Shape* Rectangle::clone() const
{
    return new Rectangle(*this);
}
