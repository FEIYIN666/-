#pragma once

#include "Shape.h"

// 长方形（继承自图形基类）
class Rectangle : public Shape
{
public:
    Rectangle(double length, double width);

    double length() const { return m_length; }
    double width() const { return m_width; }

    double area() const override;
    double perimeter() const override;
    std::string name() const override;
    std::string params() const override;
    std::string formulaHint() const override;
    Shape* clone() const override;
    std::string typeTag() const override;       // 类型标记（实验六）
    void save(std::ostream& os) const override; // 保存图形数据（实验六）

private:
    double m_length; // 长
    double m_width;  // 宽
};
