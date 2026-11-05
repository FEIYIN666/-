#include "Square.h"

#include <ostream>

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

// 实验六：返回类型标记，供文件保存和读取时识别具体图形。
std::string Square::typeTag() const
{
    return "Square";
}

// 实验六：把图形类型和参数写入输出流（各参数之间用空格分隔）。
void Square::save(std::ostream& os) const
{
    os << typeTag() << ' ' << m_side << '\n';
}
