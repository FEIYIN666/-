#pragma once

#include "Shape.h"

// 图形工厂接口。
// 依赖关系：题库通过该接口生成题目对象，而不直接依赖某个具体图形类，
// 体现“面向接口（抽象类）编程，不要面向实现编程”的依赖倒置原则。
class IShapeFactory
{
public:
    virtual ~IShapeFactory() = default;

    // 随机生成一个图形对象（用 new 创建，由调用方负责释放）
    virtual Shape* createRandom() const = 0;
};

// 随机图形工厂：等概率随机生成正方形、长方形、圆形、三角形、梯形中的一种。
class RandomShapeFactory final : public IShapeFactory
{
public:
    Shape* createRandom() const override;
};
