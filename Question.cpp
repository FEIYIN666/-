#include "Question.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>

namespace
{
// 判定用户答案是否正确：允许标准答案 1% 的相对误差（且至少 0.05），
// 这样小学生用 π ≈ 3.14 计算圆形题目时也能判对。
bool isAnswerCorrect(double userAnswer, double correctAnswer)
{
    const double tolerance = std::max(0.05, std::abs(correctAnswer) * 0.01);
    return std::abs(userAnswer - correctAnswer) <= tolerance;
}
} // namespace

Question::Question(Shape* shape)
    : m_shape(shape),
      m_userArea(0.0),
      m_userPerimeter(0.0),
      m_areaCorrect(false),
      m_perimeterCorrect(false)
{
}

Question::Question(const Question& other)
    : m_shape(other.m_shape ? other.m_shape->clone() : nullptr),
      m_userArea(other.m_userArea),
      m_userPerimeter(other.m_userPerimeter),
      m_areaCorrect(other.m_areaCorrect),
      m_perimeterCorrect(other.m_perimeterCorrect)
{
}

Question& Question::operator=(const Question& other)
{
    if (this != &other)
    {
        Shape* newShape = other.m_shape ? other.m_shape->clone() : nullptr;
        delete m_shape; // 释放旧对象
        m_shape = newShape;
        m_userArea = other.m_userArea;
        m_userPerimeter = other.m_userPerimeter;
        m_areaCorrect = other.m_areaCorrect;
        m_perimeterCorrect = other.m_perimeterCorrect;
    }
    return *this;
}

Question::Question(Question&& other) noexcept
    : m_shape(other.m_shape),
      m_userArea(other.m_userArea),
      m_userPerimeter(other.m_userPerimeter),
      m_areaCorrect(other.m_areaCorrect),
      m_perimeterCorrect(other.m_perimeterCorrect)
{
    other.m_shape = nullptr;
}

Question& Question::operator=(Question&& other) noexcept
{
    if (this != &other)
    {
        delete m_shape;
        m_shape = other.m_shape;
        other.m_shape = nullptr;
        m_userArea = other.m_userArea;
        m_userPerimeter = other.m_userPerimeter;
        m_areaCorrect = other.m_areaCorrect;
        m_perimeterCorrect = other.m_perimeterCorrect;
    }
    return *this;
}

Question::~Question()
{
    delete m_shape; // Shape 的虚析构保证派生类对象被正确释放
}

void Question::setAnswers(double userArea, double userPerimeter)
{
    m_userArea = userArea;
    m_userPerimeter = userPerimeter;
    m_areaCorrect = isAnswerCorrect(userArea, m_shape->area());
    m_perimeterCorrect = isAnswerCorrect(userPerimeter, m_shape->perimeter());
}

int Question::score() const
{
    int result = 0;
    if (m_areaCorrect)
    {
        result += 50;
    }
    if (m_perimeterCorrect)
    {
        result += 50;
    }
    return result;
}

void Question::printDetail() const
{
    std::cout << std::fixed << std::setprecision(2)
              << "题目：" << *m_shape << "\n"
              << "标准答案：面积 = " << m_shape->area()
              << "，周长 = " << m_shape->perimeter() << "\n"
              << "你的答案：面积 = " << m_userArea
              << (m_areaCorrect ? "（正确）" : "（错误）") << "，周长 = " << m_userPerimeter
              << (m_perimeterCorrect ? "（正确）" : "（错误）") << "\n"
              << "本题得分：" << score() << " 分\n";
}
