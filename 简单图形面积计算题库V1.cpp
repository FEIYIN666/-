#include "QuestionBank.h"

#include <iostream>
#include <string>
#include <windows.h>

namespace
{
const std::string kBankFile = "geometry_bank.txt"; // 实验六：题库数据文件
}

void enableUtf8Console()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

void printMenu()
{
    std::cout << "\n================ 简单几何图形 面积周长练习系统 ================\n"
              << "1. 开始练习（随机出题，做完立即判分）\n"
              << "2. 查看成绩汇总\n"
              << "3. 回看题目（可上一题、下一题翻看）\n"
              << "4. 查看错题\n"
              << "5. 删除一道题目\n"
              << "6. 清空题库\n"
              << "7. 保存题库到文件\n"
              << "8. 从文件读取题库\n"
              << "9. 错题重做（重新判分）\n"
              << "0. 退出系统（自动保存题库）\n"
              << "==============================================================\n";
}

int main()
{
    enableUtf8Console();

    // 创建随机图形工厂（依赖关系），并构造题库（组合关系）
    RandomShapeFactory factory;
    QuestionBank questionBank(factory);

    std::cout << "欢迎使用《简单几何图形面积周长练习系统》！\n"
              << "本系统会随机出一些正方形、长方形、圆形、三角形、梯形的题目，\n"
              << "请你在纸上算一算它们的面积和周长，再把答案输入进来，\n"
              << "系统会为你判分，并汇总你的成绩。祝你越练越棒！\n";

    // 实验六：程序启动时自动读取上次保存的题库（第一次运行时还没有文件）
    questionBank.loadFromFile(kBankFile);

    bool running = true;
    while (running)
    {
        printMenu();
        const int choice = readInt("请输入你的选择（0~9）：", 0, 9);
        switch (choice)
        {
        case 1:
        {
            const int count = readInt("请输入本次练习的题目数量（1~10）：", 1, 10);
            questionBank.startPractice(count);
            break;
        }
        case 2:
            questionBank.showScoreSummary();
            break;
        case 3:
            questionBank.reviewQuestions();
            break;
        case 4:
            questionBank.showWrongQuestions();
            break;
        case 5:
        {
            if (questionBank.questionCount() == 0)
            {
                std::cout << "题库里还没有题目，不需要删除。\n";
                break;
            }

            questionBank.showQuestionList();
            const int number = readInt("请输入要删除的题号（输入 0 取消）：", 0,
                                       questionBank.questionCount());
            if (number == 0)
            {
                std::cout << "已取消删除。\n";
                break;
            }

            if (questionBank.deleteQuestion(number))
            {
                std::cout << "第 " << number << " 题已删除。\n";
            }
            else
            {
                std::cout << "删除失败，请确认题号是否正确。\n";
            }
            break;
        }
        case 6:
        {
            if (questionBank.questionCount() == 0)
            {
                std::cout << "题库本来就是空的。\n";
                break;
            }

            const int confirm = readInt("确定要清空全部题目吗？[1] 确定 [0] 取消：", 0, 1);
            if (confirm == 1)
            {
                questionBank.clearQuestions();
                std::cout << "题库已清空。\n";
            }
            else
            {
                std::cout << "已取消清空。\n";
            }
            break;
        }
        case 7:
        {
            if (questionBank.saveToFile(kBankFile))
            {
                std::cout << "题库已保存到“" << kBankFile << "”（共 "
                          << questionBank.questionCount() << " 题）。\n";
            }
            else
            {
                std::cout << "保存失败，请检查文件是否被占用或没有写入权限。\n";
            }
            break;
        }
        case 8:
        {
            if (questionBank.questionCount() > 0)
            {
                const int confirm = readInt(
                    "读取文件会覆盖当前题库，确定吗？[1] 确定 [0] 取消：", 0, 1);
                if (confirm == 0)
                {
                    std::cout << "已取消读取。\n";
                    break;
                }
            }
            questionBank.loadFromFile(kBankFile);
            break;
        }
        case 9:
            // 新增：错题重做并重新判分，做完自动存盘
            questionBank.redoWrongQuestions(kBankFile);
            break;
        case 0:
            running = false;
            // 实验六：退出时自动保存题目对象，下次启动时可以继续查看
            if (questionBank.saveToFile(kBankFile))
            {
                std::cout << "题库已自动保存到“" << kBankFile << "”。\n";
            }
            else
            {
                std::cout << "自动保存失败，请检查文件是否被占用或没有写入权限。\n";
            }
            std::cout << "谢谢使用，再见！好好练习，你一定越来越棒！\n";
            break;
        default:
            break;
        }
    }

    return 0;
}