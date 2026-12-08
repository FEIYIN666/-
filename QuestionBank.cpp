#include "QuestionBank.h"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

namespace
{
constexpr const char* kFileMagic = "GEOMETRY_BANK_V1"; 
constexpr int kMaxQuestionCount = 100000;              
} // namespace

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
        if (std::cin.fail() || !std::isfinite(value))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "输入无效，请输入一个有限数字。\n";
            continue;
        }
        return value;
    }
}

QuestionBank::QuestionBank(const IShapeFactory& factory)
    : m_factory(factory)
{
}

// 实验五：增加一道题。unique_ptr 作为参数保证所有权转移意图明确：
// 调用者交出图形对象，题库中的 Question 接管并在析构时释放。
Question& QuestionBank::addQuestion(std::unique_ptr<Shape> shape)
{
    if (!shape)
    {
        throw std::invalid_argument("addQuestion: shape 不能为空");
    }

    // repository.emplace 内部调用 vector::emplace_back，
    // 直接把 unique_ptr 交给 Question 构造函数，避免临时对象和额外拷贝。
    return m_questions.emplace(std::move(shape));
}

const Question& QuestionBank::questionAt(int number) const
{
    if (number < 1 || number > questionCount())
    {
        throw std::out_of_range("questionAt: 题号越界");
    }
    return m_questions[static_cast<std::size_t>(number - 1)];
}

void QuestionBank::startPractice(int questionCount)
{
    const std::size_t batchStart = m_questions.size();

    for (int i = 0; i < questionCount; ++i)
    {
        // 依赖工厂随机创建图形对象；先交给 unique_ptr 管理，
        // 即使后续 vector 扩容失败也不会泄漏。
        std::unique_ptr<Shape> shape(m_factory.createRandom());
        if (!shape)
        {
            std::cout << "出题失败，本次练习提前结束。\n";
            break;
        }

        // 实验五：addQuestion 内部使用 emplace_back 原地构造题目对象。
        Question& question = addQuestion(std::move(shape));

        std::cout << "\n第 " << m_questions.size() << " 题：" << question.shape() << "\n"
                  << "提示：" << question.shape().formulaHint() << "\n";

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
    }

    const int batchCount = static_cast<int>(m_questions.size() - batchStart);
    if (batchCount == 0)
    {
        std::cout << "本次没有生成题目，请重新选择练习。\n";
        return;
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
              << "题目数量：" << batchCount << "，满分：" << batchCount * 100 << " 分\n"
              << "本次得分：" << batchScore << " 分\n"
              << "全部答对的题目：" << batchCorrect << " 题\n"
              << "正确率：" << std::fixed << std::setprecision(1)
              << batchCorrect * 100.0 / batchCount << "%\n"
              << "===============================================\n";
}

int QuestionBank::totalScore() const
{
    int sum = 0;
    for (const Question& question : m_questions)
    {
        sum += question.score();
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
    for (const Question& question : m_questions)
    {
        if (question.allCorrect())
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

// 新增功能：错题重做并重新判分。
// 关键点：重做的是“原来那道题”（同一个 Question、同一个图形对象），
// 只是用 setAnswers 覆盖旧答案并重新判定，因此参数完全一致，可以前后对比。
// 不做增删题目的操作，所以按下标遍历是安全的。
void QuestionBank::redoWrongQuestions(const std::string& fileName)
{
    if (m_questions.empty())
    {
        std::cout << "题库里还没有题目，先选择“1. 开始练习”吧！\n";
        return;
    }

    // 第一步：先把错题的题号收集起来，避免做题过程中反复判断
    std::vector<std::size_t> wrongIndexes;
    for (std::size_t i = 0; i < m_questions.size(); ++i)
    {
        if (!m_questions[i].allCorrect())
        {
            wrongIndexes.push_back(i);
        }
    }

    if (wrongIndexes.empty())
    {
        std::cout << "太棒了，没有错题，不需要重做！\n";
        return;
    }

    int scoreBefore = 0;
    for (std::size_t index : wrongIndexes)
    {
        scoreBefore += m_questions[index].score();
    }

    std::cout << "\n==================== 错题重做 ====================\n"
              << "共 " << wrongIndexes.size()
              << " 道错题，重新算一遍，答对就会从错题里消失。\n";

    int fixedCount = 0;
    for (std::size_t k = 0; k < wrongIndexes.size(); ++k)
    {
        Question& question = m_questions[wrongIndexes[k]];

        std::cout << "\n---------- 错题 " << k + 1 << " / " << wrongIndexes.size()
                  << "（题库第 " << wrongIndexes[k] + 1 << " 题）----------\n";
        question.printDetail(); // 题目、标准答案、上次答案与得分

        const double userArea = readDouble("请重新计算面积：");
        const double userPerimeter = readDouble("请重新计算周长：");

        // 覆盖旧答案，内部会按 1% 容差重新判定面积和周长
        question.setAnswers(userArea, userPerimeter);

        const int qScore = question.score();
        if (qScore == 100)
        {
            ++fixedCount;
            std::cout << "订正成功！本题得分：100 分。\n";
        }
        else
        {
            std::cout << "还不对哦，本题得分：" << qScore << " 分（面积 "
                      << (question.areaCorrect() ? "正确" : "错误") << "，周长 "
                      << (question.perimeterCorrect() ? "正确" : "错误") << "）\n";
        }
    }

    int scoreAfter = 0;
    for (std::size_t index : wrongIndexes)
    {
        scoreAfter += m_questions[index].score();
    }

    std::cout << "\n================== 错题重做结果 ==================\n"
              << "本次重做：" << wrongIndexes.size() << " 题\n"
              << "订正成功：" << fixedCount << " 题，仍错 "
              << wrongIndexes.size() - static_cast<std::size_t>(fixedCount) << " 题\n"
              << "这些题的得分：" << scoreBefore << " 分 → " << scoreAfter << " 分\n"
              << "==================================================\n";

    // 重做结果立即存盘，避免直接关窗口时丢失
    if (!fileName.empty())
    {
        if (saveToFile(fileName))
        {
            std::cout << "重做结果已保存到“" << fileName << "”。\n";
        }
        else
        {
            std::cout << "保存失败，请用菜单 7 手动保存。\n";
        }
    }
}

void QuestionBank::showQuestionList() const
{
    if (m_questions.empty())
    {
        std::cout << "题库里还没有题目。\n";
        return;
    }

    std::cout << "\n==================== 题目列表 ====================\n";
    for (std::size_t i = 0; i < m_questions.size(); ++i)
    {
        const Question& question = m_questions[i];
        std::cout << "第 " << i + 1 << " 题：" << question.shape()
                  << "，本题得分 " << question.score() << " 分\n";
    }
    std::cout << "共 " << m_questions.size() << " 题\n"
              << "==================================================\n";
}

bool QuestionBank::deleteQuestion(int number)
{
    if (number < 1 || number > questionCount())
    {
        return false;
    }
    return m_questions.removeAt(static_cast<std::size_t>(number - 1));
}

void QuestionBank::clearQuestions()
{
    m_questions.clear(); // 实验五：调用 vector::clear 清空所有题目
}

bool QuestionBank::saveToFile(const std::string& fileName) const//写入操作（存盘）
{
    std::ofstream out(fileName, std::ios::out | std::ios::trunc);
    if (!out)
    {
        return false;
    }

    // 保存足够多的有效数字，保证重新读取后数值不变。
    out << std::setprecision(std::numeric_limits<double>::max_digits10);
    out << kFileMagic << '\n';
    out << m_questions.size() << '\n';
    for (const Question& question : m_questions)
    {
        question.save(out);
    }

    // 显式 flush/close，确保磁盘写入错误（例如磁盘已满）能被检测到。
    out.flush();
    if (!out)
    {
        return false;
    }
    out.close();
    return !out.fail();
}

bool QuestionBank::loadFromFile(const std::string& fileName)//读取操作（读盘）
{
    std::ifstream in(fileName);
    if (!in)
    {
        std::cout << "没有找到题库文件“" << fileName << "”，当前题库保持不变。\n";
        return false;
    }

    std::string magic;
    int count = 0;
    if (!(in >> magic >> count) || magic != kFileMagic || count < 0 ||
        count > kMaxQuestionCount)
    {
        std::cout << "题库文件“" << fileName << "”格式不正确，读取失败。\n";
        return false;
    }

    // 先读到临时容器，全部成功后再替换当前题库，避免读到一半破坏原有数据。
    std::vector<Question> loaded;
    loaded.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i)
    {
        std::unique_ptr<Question> question = Question::loadFrom(in, m_factory);
        if (!question)
        {
            std::cout << "题库文件“" << fileName << "”中第 " << i + 1
                      << " 道题读取失败，已取消读取。\n";
            return false;
        }
        loaded.push_back(std::move(*question)); // vector::push_back
    }

    m_questions.clear();
    m_questions.reserve(static_cast<std::size_t>(count));
    for (Question& question : loaded)
    {
        m_questions.add(std::move(question)); // 用 push_back 把题目追加到题库
    }

    // 实验六：显式调用 close() 关闭文件流（指导书要求掌握 close 方法）。
    in.close();

    std::cout << "已从“" << fileName << "”读取 " << count << " 道题目。\n";
    return true;
}