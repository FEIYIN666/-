#include "Trapezoid.h"

#include <cmath>

Trapezoid::Trapezoid(double topBase, double bottomBase, double height)
    : m_topBase(topBase), m_bottomBase(bottomBase), m_height(height)
{
}

double Trapezoid::leg() const
{
    const double halfDiff = (m_bottomBase - m_topBase) / 2.0;
    return std::sqrt(halfDiff * halfDiff + m_height * m_height);
}

double Trapezoid::area() const
{
    return (m_topBase + m_bottomBase) * m_height / 2.0;
}

double Trapezoid::perimeter() const
{
    return m_topBase + m_bottomBase + 2.0 * leg();
}

std::string Trapezoid::name() const
{
    return "梯形";
}

std::string Trapezoid::params() const
{
    return "上底 = " + formatNumber(m_topBase) + "，下底 = " + formatNumber(m_bottomBase) +
        "，高 = " + formatNumber(m_height);
}

std::string Trapezoid::formulaHint() const
{
    return "梯形：面积 = (上底 + 下底) × 高 ÷ 2；周长 = 上底 + 下底 + 左腰 + 右腰";
}

Shape* Trapezoid::clone() const
{
    return new Trapezoid(*this);
}
