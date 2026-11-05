#pragma once

#include "Question.h"
#include "Repository.h"
#include "ShapeFactory.h"

#include <memory>
#include <string>

// 带容错处理的整数/实数输入（题库与主菜单共用）
int readInt(const std::string& prompt, int minValue, int maxValue);
double readDouble(const std::string& prompt);

// 题库类（组合关系：包含多道题目对象；依赖关系：依赖图形工厂生成题目）。
// 对应实验三、实验四的功能：
//   - 随机出题（正方形/长方形/圆形/三角形/梯形）
//   - 用户输入面积、周长并判分
//   - 汇总成绩、回看题目、查看错题
// 对应实验五：用类模板 Repository<Question>（内部为 vector）组织题目，
//   支持增加、删除、清空和遍历题目。
// 对应实验六：把题库中的题目对象保存到文件，并在下次启动时读取。
class QuestionBank
{
public:
    explicit QuestionBank(const IShapeFactory& factory);

    void startPractice(int questionCount); // 开始一次练习（随机出题并判分）
    void showScoreSummary() const;         // 汇总并输出总成绩
    void reviewQuestions() const;          // 回看所有题目（可上一题/下一题）
    void showWrongQuestions() const;       // 查看错题
    void showQuestionList() const;         // 显示题号与图形，便于选择删除

    // 实验五：vector 对象的增加、删除、清空与访问
    Question& addQuestion(std::unique_ptr<Shape> shape); // 增加一道题并返回引用
    bool deleteQuestion(int number); // 删除第 number 题（题号从 1 开始）
    void clearQuestions();           // 清空题库中的所有题目
    const Question& questionAt(int number) const; // 按题号访问（1 开始，越界抛异常）

    // 实验六：对象（题目）的文件保存与读取
    bool saveToFile(const std::string& fileName) const;
    bool loadFromFile(const std::string& fileName);

    int questionCount() const { return static_cast<int>(m_questions.size()); }
    int totalScore() const;   // 总分
    int maxScore() const;     // 满分
    int correctCount() const; // 全部答对的题数

private:
    const IShapeFactory& m_factory;    // 依赖关系：题库依赖图形工厂
    Repository<Question> m_questions;  // 组合关系：题目集合（内部用 vector 组织）
    // 说明：vector 中存放的是 Question 对象；每个 Question 内部用 Shape* 指向
    // 具体图形对象，因此不同派生类图形可以统一由基类指针多态处理。
};