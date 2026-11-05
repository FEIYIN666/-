#pragma once

#include <iosfwd>
#include <string>

// 将数值格式化为两位小数的字符串（便于题目显示）
std::string formatNumber(double value);

// 图形基类（抽象类）：统一所有几何图形的接口。
// 对应实验三（继承与派生）、实验四（多态性与虚函数）。
// 面积、周长、名称、参数描述、公式提示均设计为纯虚函数，由各派生类实现；
// 析构函数声明为虚函数，保证通过基类指针 delete 派生类对象时正确释放。
class Shape
{
public:
    virtual ~Shape() = default;

    virtual double area() const = 0;              // 面积（纯虚函数）
    virtual double perimeter() const = 0;         // 周长（纯虚函数）
    virtual std::string name() const = 0;         // 图形名称，如“正方形”
    virtual std::string params() const = 0;       // 图形参数描述，如“边长 = 5.00”
    virtual std::string formulaHint() const = 0;  // 计算公式提示（面向小学生）
    virtual Shape* clone() const = 0;             // 深拷贝自身（供题目对象复制）

    // 实验六（输入、输出流）：每个派生类提供自己的类型标记和保存方式，
    // 这样题库通过基类指针就能把不同形状的数据写入文件。
    virtual std::string typeTag() const = 0;       // 类型标记，如 "Square"
    virtual void save(std::ostream& os) const = 0; // 保存“类型 + 参数”

    // 操作符重载：用 << 输出图形信息（内部调用虚函数，体现多态）
    friend std::ostream& operator<<(std::ostream& os, const Shape& shape);
};