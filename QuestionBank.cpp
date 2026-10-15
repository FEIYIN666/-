#include "QuestionBank.h"

#include <iomanip>
#include <iostream>
#include <limits>

int readInt(const std::string& prompt, int minValue, int maxValue)
{
    int value = 0;
    while (true)
    {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "输入无效，请输入一个整数。\n";
            continue;
        }
        if (value < minValue || value > maxValue)
        {
            std::cout << "输入无效，请输入 " << minValue << " ~ " << maxValue
                      << " 之间的整数。\n";
            continue;
        }
        return value;
    }
}

double readDouble(const std::string& prompt)
{
    double value = 0.0;
    while (true)
    {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "输入无效，请输入一个数字。\n";
            continue;
        }
        return value;
    }
}

QuestionBank::QuestionBank(const IShapeFactory& factory)
    : m_factory(factory)
{
}

void QuestionBank::startPractice(int questionCount)
{
    const std::size_t batchStart = m_questions.size();

    for (int i = 0; i < questionCount; ++i)
    {
        // 依赖工厂随机创建图形对象（new 创建）
        Shape* shape = m_factory.createRandom();
        Question question(shape); // 题目对象接管图形对象的所有权

        std::cout << "\n第 " << m_questions.size() + 1 << " 题：" << *shape << "\n"
                  << "提示：" << shape->formulaHint() << "\n";

        const double userArea = readDouble("请输入你计算的面积：");
        const double userPerimeter = readDouble("请输入你计算的周长：");
        question.setAnswers(userArea, userPerimeter);

        const int qScore = question.score();
        std::cout << "本题得分：" << qScore << " 分（面积 "
                  << (question.areaCorrect() ? "正确" : "错误") << "，周长 "
                  << (question.perimeterCorrect() ? "正确" : "错误") << "）\n";
        if (qScore == 100)
        {
            std::cout << "太棒了，全对！\n";
        }
        else if (qScore == 0)
        {
            std::cout << "别灰心，先看看提示里的公式，再算一算吧！\n";
        }
        else
        {
            std::cout << "继续加油，还差一点就全对了！\n";
        }

        m_questions.push_back(std::move(question));
    }

    // 本次练习的成绩汇总
    int batchScore = 0;
    int batchCorrect = 0;
    for (std::size_t j = batchStart; j < m_questions.size(); ++j)
    {
        batchScore += m_questions[j].score();
        if (m_questions[j].allCorrect())
        {
            ++batchCorrect;
        }
    }

    std::cout << "\n================ 本次练习成绩 ================\n"
              << "题目数量：" << questionCount << "，满分：" << questionCount * 100 << " 分\n"
              << "本次得分：" << batchScore << " 分\n"
              << "全部答对的题目：" << batchCorrect << " 题\n"
              << "正确率：" << std::fixed << std::setprecision(1)
              << batchCorrect * 100.0 / questionCount << "%\n"
              << "===============================================\n";
}

int QuestionBank::totalScore() const
{
    int sum = 0;
    for (const Question& q : m_questions)
    {
        sum += q.score();
    }
    return sum;
}

int QuestionBank::maxScore() const
{
    return questionCount() * 100;
}

int QuestionBank::correctCount() const
{
    int count = 0;
    for (const Question& q : m_questions)
    {
        if (q.allCorrect())
        {
            ++count;
        }
    }
    return count;
}

void QuestionBank::showScoreSummary() const
{
    const int count = questionCount();
    if (count == 0)
    {
        std::cout << "还没有做过题目，先选择“1. 开始练习”吧！\n";
        return;
    }

    const double rate = correctCount() * 100.0 / count;
    std::cout << "\n==================== 成绩汇总 ====================\n"
              << "共做题数：" << count << " 题\n"
              << "满分：" << maxScore() << " 分\n"
              << "你的总分：" << totalScore() << " 分\n"
              << "全部答对的题目：" << correctCount() << " 题\n"
              << "正确率：" << std::fixed << std::setprecision(1) << rate << "%\n"
              << "评语：";
    if (rate >= 90.0)
    {
        std::cout << "太优秀了，你是小小数学家！\n";
    }
    else if (rate >= 70.0)
    {
        std::cout << "很不错，继续保持！\n";
    }
    else if (rate >= 50.0)
    {
        std::cout << "还行，多练几次会更棒！\n";
    }
    else
    {
        std::cout << "别着急，看看错题和公式提示，再练一次吧！\n";
    }
    std::cout << "==================================================\n";
}

void QuestionBank::reviewQuestions() const
{
    const int count = questionCount();
    if (count == 0)
    {
        std::cout << "还没有做过题目，先选择“1. 开始练习”吧！\n";
        return;
    }

    int index = 0;
    while (true)
    {
        std::cout << "\n==================== 回看题目 ====================\n"
                  << "第 " << index + 1 << " / " << count << " 题：\n";
        m_questions[index].printDetail();
        std::cout << "[1] 上一题  [2] 下一题  [3] 退出回看\n";

        const int choice = readInt("请输入你的选择：", 1, 3);
        if (choice == 1)
        {
            if (index > 0)
            {
                --index;
            }
            else
            {
                std::cout << "已经是第一题了。\n";
            }
        }
        else if (choice == 2)
        {
            if (index < count - 1)
            {
                ++index;
            }
            else
            {
                std::cout << "已经是最后一题了。\n";
            }
        }
        else
        {
            break; // 退出回看
        }
    }
}

void QuestionBank::showWrongQuestions() const
{
    if (m_questions.empty())
    {
        std::cout << "还没有做过题目，先选择“1. 开始练习”吧！\n";
        return;
    }

    int wrongCount = 0;
    for (std::size_t i = 0; i < m_questions.size(); ++i)
    {
        if (!m_questions[i].allCorrect())
        {
            std::cout << "\n错题 " << i + 1 << "：\n";
            m_questions[i].printDetail();
            ++wrongCount;
        }
    }

    if (wrongCount == 0)
    {
        std::cout << "太棒了，没有错题！\n";
    }
    else
    {
        std::cout << "\n共 " << wrongCount << " 道错题，看看公式提示，再做一次吧！\n";
    }
}
