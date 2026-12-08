#pragma once

#include "Shape.h"

#include <iosfwd>
#include <memory>

class IShapeFactory;

// 一道题目：包含一个图形对象（基类指针，多态）、用户答案与判定结果。
// 题目对象“拥有”图形对象（new 创建、delete 释放），
// 因此按五法则实现析构、拷贝、赋值与移动操作（实验一：三大函数/五法则）。
class Question
{
public:
    explicit Question(Shape* shape); // 取得图形对象的所有权
    explicit Question(std::unique_ptr<Shape> shape); // 从 unique_ptr 取得所有权
    Question(const Question& other); // 深拷贝（调用 clone）
    Question& operator=(const Question& other);
    Question(Question&& other) noexcept;
    Question& operator=(Question&& other) noexcept;
    ~Question();

    // 用户输入面积、周长答案并判定正误
    void setAnswers(double userArea, double userPerimeter);

    bool areaCorrect() const { return m_areaCorrect; }
    bool perimeterCorrect() const { return m_perimeterCorrect; }
    bool allCorrect() const { return m_areaCorrect && m_perimeterCorrect; }
    int score() const; // 本题得分：面积正确 +50，周长正确 +50

    const Shape& shape() const { return *m_shape; } // 暴露基类引用（多态调用入口）
    void printDetail() const; // 输出题目、标准答案、用户答案与判定

    // 实验六（输入、输出流）：把题目对象保存到流中，或从流中恢复题目对象。
    void save(std::ostream& os) const;
    static std::unique_ptr<Question> loadFrom(std::istream& is, const IShapeFactory& factory);

private:
    Shape* m_shape; // 基类指针，指向具体的图形对象（多态）
    double m_userArea;
    double m_userPerimeter;
    bool m_areaCorrect;
    bool m_perimeterCorrect;
};