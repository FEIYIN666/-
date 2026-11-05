#pragma once

#include "Shape.h"

// 三角形（继承自图形基类）
class Triangle : public Shape
{
public:
    Triangle(); // 默认构造函数：三边均为 0
    Triangle(double a, double b, double c);

    // 修改三条边；合法性由 isValid() 统一判断
    void setSides(double a, double b, double c);

    bool isValid() const;        // 三条边能否构成三角形（三角形不等式）
    bool isRightTriangle() const; // 是否直角三角形（勾股定理）

    double a() const { return m_a; }
    double b() const { return m_b; }
    double c() const { return m_c; }

    double area() const override;
    double perimeter() const override;
    std::string name() const override;
    std::string params() const override;
    std::string formulaHint() const override;
    Shape* clone() const override;
    std::string typeTag() const override;       // 类型标记（实验六）
    void save(std::ostream& os) const override; // 保存图形数据（实验六）

private:
    double m_a;
    double m_b;
    double m_c;
};
