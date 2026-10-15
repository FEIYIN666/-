#include "Triangle.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr double kEpsilon = 1e-9;
} // namespace

Triangle::Triangle()
    : m_a(0.0), m_b(0.0), m_c(0.0)
{
}

Triangle::Triangle(double a, double b, double c)
    : m_a(a), m_b(b), m_c(c)
{
}

void Triangle::setSides(double a, double b, double c)
{
    m_a = a;
    m_b = b;
    m_c = c;
}

bool Triangle::isValid() const
{
    return m_a > 0.0 && m_b > 0.0 && m_c > 0.0 &&
        m_a + m_b > m_c && m_a + m_c > m_b && m_b + m_c > m_a;
}

bool Triangle::isRightTriangle() const
{
    if (!isValid())
    {
        return false;
    }

    const double longest = std::max({ m_a, m_b, m_c });
    double first = m_a;
    double second = m_b;

    if (std::abs(longest - m_a) < kEpsilon)
    {
        first = m_b;
        second = m_c;
    }
    else if (std::abs(longest - m_b) < kEpsilon)
    {
        first = m_a;
        second = m_c;
    }

    return std::abs(first * first + second * second - longest * longest) < kEpsilon;
}

double Triangle::perimeter() const
{
    return m_a + m_b + m_c;
}

double Triangle::area() const
{
    if (!isValid())
    {
        return 0.0;
    }
    const double semiPerimeter = perimeter() / 2.0;
    return std::sqrt(semiPerimeter * (semiPerimeter - m_a) *
        (semiPerimeter - m_b) * (semiPerimeter - m_c));
}

std::string Triangle::name() const
{
    return "三角形";
}

std::string Triangle::params() const
{
    return "三边 = " + formatNumber(m_a) + "、" + formatNumber(m_b) +
        "、" + formatNumber(m_c);
}

std::string Triangle::formulaHint() const
{
    return "三角形：周长 = 三边之和；面积用海伦公式计算";
}

Shape* Triangle::clone() const
{
    return new Triangle(*this);
}
