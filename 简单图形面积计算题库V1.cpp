
#include "QuestionBank.h"

#include <iostream>
#include <windows.h>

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
              << "0. 退出系统\n"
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

    bool running = true;
    while (running)
    {
        printMenu();
        const int choice = readInt("请输入你的选择（0~4）：", 0, 4);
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
        case 0:
            running = false;
            std::cout << "谢谢使用，再见！好好练习，你一定越来越棒！\n";
            break;
        default:
            break;
        }
    }

    return 0;
}
