#pragma once

#include "Shape.h"

// 正方形（继承自图形基类）
class Square : public Shape
{
public:
    explicit Square(double side);

    double side() const { return m_side; }

    double area() const override;
    double perimeter() const override;
    std::string name() const override;
    std::string params() const override;
    std::string formulaHint() const override;
    Shape* clone() const override;

private:
    double m_side; // 边长
};
