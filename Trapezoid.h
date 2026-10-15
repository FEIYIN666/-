#pragma once

#include "Shape.h"

// 等腰梯形（继承自图形基类）：由“上底、下底、高”唯一确定，
// 两腰长度按勾股定理由（下底 - 上底）/ 2 与高计算得出。
class Trapezoid : public Shape
{
public:
    Trapezoid(double topBase, double bottomBase, double height);

    double topBase() const { return m_topBase; }
    double bottomBase() const { return m_bottomBase; }
    double height() const { return m_height; }
    double leg() const; // 腰长

    double area() const override;
    double perimeter() const override;
    std::string name() const override;
    std::string params() const override;
    std::string formulaHint() const override;
    Shape* clone() const override;

private:
    double m_topBase;    // 上底
    double m_bottomBase; // 下底
    double m_height;     // 高
};
