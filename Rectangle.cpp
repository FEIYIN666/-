#include "Rectangle.h"

#include <ostream>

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

// 实验六：返回类型标记，供文件保存和读取时识别具体图形。
std::string Rectangle::typeTag() const
{
    return "Rectangle";
}

// 实验六：把图形类型和参数写入输出流（各参数之间用空格分隔）。
void Rectangle::save(std::ostream& os) const
{
    os << typeTag() << ' ' << m_length << ' ' << m_width << '\n';
}
