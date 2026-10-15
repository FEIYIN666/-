#pragma once

#include "Question.h"
#include "ShapeFactory.h"

#include <string>
#include <vector>

// 带容错处理的整数/实数输入（题库与主菜单共用）
int readInt(const std::string& prompt, int minValue, int maxValue);
double readDouble(const std::string& prompt);

// 题库类（组合关系：包含多道题目对象；依赖关系：依赖图形工厂生成题目）。
// 对应实验三、实验四的功能：
//   - 随机出题（正方形/长方形/圆形/三角形/梯形）
//   - 用户输入面积、周长并判分
//   - 汇总成绩、回看题目、查看错题
class QuestionBank
{
public:
    explicit QuestionBank(const IShapeFactory& factory);

    void startPractice(int questionCount); // 开始一次练习（随机出题并判分）
    void showScoreSummary() const;         // 汇总并输出总成绩
    void reviewQuestions() const;          // 回看所有题目（可上一题/下一题）
    void showWrongQuestions() const;       // 查看错题

    int questionCount() const { return static_cast<int>(m_questions.size()); }
    int totalScore() const;   // 总分
    int maxScore() const;     // 满分
    int correctCount() const; // 全部答对的题数

private:
    const IShapeFactory& m_factory;    // 依赖关系：题库依赖图形工厂
    std::vector<Question> m_questions; // 组合关系：题目集合（每个题目内含基类指针）
};
