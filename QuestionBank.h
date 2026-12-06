#pragma once

#include "Question.h"
#include "Repository.h"
#include "ShapeFactory.h"

#include <memory>
#include <string>

// 带容错处理的整数/实数输入（题库与主菜单共用）
int readInt(const std::string& prompt, int minValue, int maxValue);
double readDouble(const std::string& prompt);

class QuestionBank
{
public:
    explicit QuestionBank(const IShapeFactory& factory);

    void startPractice(int questionCount);
    void showScoreSummary() const;         
    void reviewQuestions() const;          
    void showWrongQuestions() const;       
    void showQuestionList() const;         

    // 新增：错题重做并重新判分（复用原题对象，答对后自动从错题中消失）
    // fileName 非空时，重做结束后自动存盘，避免结果丢失。
    void redoWrongQuestions(const std::string& fileName = std::string());

    // 实验五：vector 对象的增加、删除、清空与访问
    Question& addQuestion(std::unique_ptr<Shape> shape); // 增加一道题并返回引用
    bool deleteQuestion(int number); // 删除第 number 题（题号从 1 开始）
    void clearQuestions();           // 清空题库中的所有题目
    const Question& questionAt(int number) const; // 按题号访问（1 开始，越界抛异常）

    bool saveToFile(const std::string& fileName) const;
    bool loadFromFile(const std::string& fileName);

    int questionCount() const { return static_cast<int>(m_questions.size()); }
    int totalScore() const;   // 总分
    int maxScore() const;     // 满分
    int correctCount() const; // 全部答对的题数

private:
    const IShapeFactory& m_factory;    
    Repository<Question> m_questions;  
  
};