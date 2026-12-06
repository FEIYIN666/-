#pragma once

#include <iosfwd>
#include <string>

// 将数值格式化为两位小数的字符串（便于题目显示）
std::string formatNumber(double value);
class Shape
{
public:
    virtual ~Shape() = default;

    virtual double area() const = 0;              // 面积（纯虚函数）
    virtual double perimeter() const = 0;         // 周长（纯虚函数）
    virtual std::string name() const = 0;         
    virtual std::string params() const = 0;       
    virtual std::string formulaHint() const = 0;  
    virtual Shape* clone() const = 0;             

    // 实验六（输入、输出流）：每个派生类提供自己的类型标记和保存方式，
    virtual std::string typeTag() const = 0;       
    virtual void save(std::ostream& os) const = 0; 

    // 操作符重载：用 << 输出图形信息（内部调用虚函数，体现多态）
    friend std::ostream& operator<<(std::ostream& os, const Shape& shape);
};