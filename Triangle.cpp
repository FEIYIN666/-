#include "Triangle.h"

#include <ostream>

#include <algorithm>
#include <cmath>

// 浮点数比较时使用一个很小的误差值，避免因为计算误差导致判断失败。
namespace
{
constexpr double kEpsilon = 1e-9;
} // namespace

// 默认构造函数：将三边初始化为 0，表示尚未设置具体尺寸。
Triangle::Triangle()
    : m_a(0.0), m_b(0.0), m_c(0.0)
{
}

// 带参数构造函数：直接保存三角形三边长度。
Triangle::Triangle(double a, double b, double c)
    : m_a(a), m_b(b), m_c(c)
{
}

// 设置三角形三条边的长度。
void Triangle::setSides(double a, double b, double c)
{
    m_a = a;
    m_b = b;
    m_c = c;
}

// 判断当前三边是否能构成有效三角形。
// 规则：三边都必须为正数，并且任意两边之和都大于第三边。
bool Triangle::isValid() const
{
    return m_a > 0.0 && m_b > 0.0 && m_c > 0.0 &&
        m_a + m_b > m_c && m_a + m_c > m_b && m_b + m_c > m_a;
}

// 判断是否为直角三角形。
// 思路：先找出最长边，再验证两短边平方和是否等于最长边平方。
bool Triangle::isRightTriangle() const
{
    if (!isValid())
    {
        return false;
    }

    const double longest = std::max({ m_a, m_b, m_c });
    double first = m_a;
    double second = m_b;

    // 由于最长边可能是任意一条，所以需要把另一两边重新组合成“直角边”。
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

    // 通过勾股定理判断：a² + b² = c²（在允许误差范围内成立）。
    return std::abs(first * first + second * second - longest * longest) < kEpsilon;
}

// 计算三角形周长：三边长度加总。
double Triangle::perimeter() const
{
    return m_a + m_b + m_c;
}

// 计算三角形面积，使用海伦公式。
// 先求半周长，再根据 s(s-a)(s-b)(s-c) 开平方得到面积。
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

// 返回图形名称，用于生成题目或展示信息。
std::string Triangle::name() const
{
    return "三角形";
}

// 返回当前三角形的参数描述，例如：“三边 = 3、4、5”。
std::string Triangle::params() const
{
    return "三边 = " + formatNumber(m_a) + "、" + formatNumber(m_b) +
        "、" + formatNumber(m_c);
}

// 提示用户该图形的计算公式，方便理解题目和答案。
std::string Triangle::formulaHint() const
{
    return "三角形：周长 = 三边之和；面积用海伦公式计算";
}

// 复制当前对象，方便题库中创建新的三角形实例。
Shape* Triangle::clone() const
{
    return new Triangle(*this);
}

// 实验六：返回类型标记，供文件保存和读取时识别具体图形。
std::string Triangle::typeTag() const
{
    return "Triangle";
}

// 实验六：把图形类型和参数写入输出流（各参数之间用空格分隔）。
void Triangle::save(std::ostream& os) const
{
    os << typeTag() << ' ' << m_a << ' ' << m_b << ' ' << m_c << '\n';
}
