#pragma once

#include "Shape.h"

// 圆形（继承自图形基类）
class Circle : public Shape
{
public:
    explicit Circle(double radius);

    double radius() const { return m_radius; }

    double area() const override;
    double perimeter() const override;
    std::string name() const override;
    std::string params() const override;
    std::string formulaHint() const override;
    Shape* clone() const override;
    std::string typeTag() const override;       // 类型标记（实验六）
    void save(std::ostream& os) const override; // 保存图形数据（实验六）

private:
    double m_radius; // 半径
};
