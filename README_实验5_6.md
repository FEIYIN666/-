# 实验五、实验六完成说明

本说明对应《面向对象程序设计（C++）实验指导书》中的：

- **实验五　模板和 vector 容器的使用**
- **实验六　输入、输出流**

原项目已经具备图形类层次、`ShapeFactory`、`Question` 和 `QuestionBank` 的基础结构。本次在原有代码上补强了容器接口、所有权管理和文件容错，并增加了独立验证程序。

## 一、实验五完成内容

### 1. 类模板与 vector

`Repository.h` 中的 `Repository<T>` 是对 `std::vector<T>` 的轻量封装，题库通过

```cpp
Repository<Question> m_questions;
```

组织多道题目。题目数量可以动态增加，不需要预先指定数组大小。

### 2. 指导书要求的 vector 函数

| 指导书函数 | 项目中的使用位置 | 作用 |
|---|---|---|
| `push_back()` | `Repository::add()` | 追加题目对象 |
| `emplace_back()` | `Repository::emplace()`、`QuestionBank::addQuestion()` | 原地构造题目，减少拷贝/移动 |
| `size()` | `Repository::size()`、`questionCount()` | 取得题目数量 |
| `begin()` / `end()` | `Repository::begin()/end()` | 范围 for 遍历题目 |
| `erase()` | `Repository::erase()`、`removeAt()`、`deleteQuestion()` | 删除题目，后面元素自动前移 |
| `clear()` | `Repository::clear()`、`clearQuestions()` | 清空题库 |

### 3. 增加、删除、清空

```cpp
Question& QuestionBank::addQuestion(std::unique_ptr<Shape> shape);
bool QuestionBank::deleteQuestion(int number);
void QuestionBank::clearQuestions();
const Question& QuestionBank::questionAt(int number) const;
```

- `addQuestion` 接收 `std::unique_ptr<Shape>`，明确表示题库接管图形对象的所有权；
- 题号从 1 开始，内部转换为 vector 下标；
- `deleteQuestion` 调用 `vector::erase`，后面的题目自动前移，题号保持连续；
- `clearQuestions` 调用 `vector::clear`，所有 `Question` 析构，进而释放各自持有的 `Shape` 对象；
- `questionAt` 用于按题号访问，越界时抛出 `std::out_of_range`。

### 4. 实验五思考题

**vector 里放对象和放对象指针有什么区别？**

- `vector<Question>` 存放对象本身，容器负责对象的构造、拷贝/移动和析构，值语义清晰，不需要手动 `delete`；扩容时可能发生对象移动，因此 `Question` 实现了移动构造函数。
- `vector<Shape*>` 可以直接存放不同派生类对象，多态调用方便，但必须手动释放，容易泄漏；如果使用 `std::vector<std::unique_ptr<Shape>>`，则由 `unique_ptr` 自动释放，兼顾多态和安全。

当前设计采用 `vector<Question>`，每个 `Question` 内部持有一个 `Shape*`（由 `Question` 的析构函数释放）。这样题库容器本身是值语义，图形对象仍然可以通过基类指针多态访问。

**基类和派生类对象能否放在同一个 vector 中？**

可以。存放基类指针（最好是 `unique_ptr<Shape>`）即可；不能直接按 `vector<Shape>` 存放，否则会发生对象切片，派生类部分丢失。

## 二、实验六完成内容

### 1. 文件格式

题库文件 `geometry_bank.txt` 的格式如下：

```text
GEOMETRY_BANK_V1
3
Square 4
16 16
Circle 2
12.566370614359172 12.566370614359172
Triangle 3 4 5
6 12
```

含义：

1. 第一行是文件格式标记；
2. 第二行是题目数量；
3. 每道题先由图形的虚函数 `save()` 写入“类型标记 + 参数”，再写入用户答案；
4. 读取时由 `ShapeFactory::createFromStream()` 根据类型标记创建具体派生类对象，再恢复答案并重新判分。

### 2. 基类对象与派生类对象的保存

`Shape` 中声明了两个纯虚函数：

```cpp
virtual std::string typeTag() const = 0;
virtual void save(std::ostream& os) const = 0;
```

五个派生类分别实现自己的类型标记和参数保存。`Question::save()` 只持有 `Shape*`，但通过虚函数调用会自动执行具体图形类的保存逻辑，因此不需要为每种图形写分支。

读取时由 `RandomShapeFactory::createFromStream()` 读取类型标记，再 `new` 出对应派生类对象，交给 `Question` 的 `unique_ptr` 构造函数接管。这样既保存了派生类数据，也避免了内存泄漏。

### 3. 文件读写接口

```cpp
bool QuestionBank::saveToFile(const std::string& fileName) const;
bool QuestionBank::loadFromFile(const std::string& fileName);
```

- `saveToFile` 使用 `std::ofstream`，写入格式标记、题目数量和每道题；`ofstream`/`ifstream` 属于 `fstream` 文件流类族，分别负责写和读；
- 写入完成后显式 `flush()`、`close()`，并检查流状态，能发现磁盘写入失败；
- `loadFromFile` 使用 `std::ifstream`，先读到临时 `vector`，全部成功后才替换当前题库，避免读到一半破坏原数据；
- 文件不存在或格式错误时返回 `false`，当前题库保持不变；
- 启动时自动读取，退出时自动保存，也可以在主菜单中手动保存/读取。

### 4. 文件容错

- 文件数量限制在 `0 ~ 100000`；
- 图形参数和用户答案必须是有限数值，拒绝 `nan`、`inf`；
- 三角形必须满足三角形不等式；
- 梯形要求上底、下底、高为正，且下底大于上底；
- 未知类型标记直接拒绝；
- 非法文件不会清空或破坏当前题库。

## 三、编译与运行

### Visual Studio

用 Visual Studio 打开 `简单图形面积计算题库V1.slnx`，选择 `x64` 配置，生成并运行即可。

### 命令行（MinGW，仅用于验证）

```powershell
g++ -std=c++20 -O2 -Wall -Wextra -Wpedantic `
  -I . tests\experiment56_test.cpp `
  Circle.cpp Question.cpp QuestionBank.cpp Rectangle.cpp Shape.cpp `
  ShapeFactory.cpp Square.cpp Trapezoid.cpp Triangle.cpp `
  -o tests\experiment56_test.exe
```

### 命令行（MSVC，仅用于验证）

在 “Developer PowerShell for VS” 中执行：

```powershell
cl /nologo /std:c++20 /EHsc /utf-8 /O2 /W4 /I. `
  tests\experiment56_test.cpp `
  Circle.cpp Question.cpp QuestionBank.cpp Rectangle.cpp Shape.cpp `
  ShapeFactory.cpp Square.cpp Trapezoid.cpp Triangle.cpp `
  /Fe:tests\experiment56_test_msvc.exe
```

主程序编译时把 `tests\experiment56_test.cpp` 换成 `简单图形面积计算题库V1.cpp` 即可。

## 四、验证结果

独立测试程序覆盖：

- `Repository<T>` 的 `push_back`、`emplace_back`、`size`、`begin/end`、`erase`、`clear`；
- 五种图形的增加、按题号访问、删除、清空；
- 五种图形的文件保存与读取；
- 用户答案与得分随题目一起保存/恢复；
- 删除后元素前移、题号连续；
- 非法三角形、未知类型、`nan` 参数、`nan` 答案被拒绝；
- 文件不存在时保留当前题库。

测试结果（GCC 13.1.0 与 MSVC 14.52.37025 均通过）：

```text
共执行 42 项检查，失败 0 项。
ALL EXPERIMENT 5/6 TESTS PASSED
```

## 五、主要修改文件

| 文件 | 修改内容 |
|---|---|
| `Repository.h` | 增加 `erase(iterator)`、`erase(first,last)`、`reserve()`，完善 vector 接口 |
| `Question.h/.cpp` | 增加 `unique_ptr` 构造函数；读取答案时检查有限值 |
| `QuestionBank.h/.cpp` | 增加 `addQuestion`、`questionAt`；改用 `unique_ptr` 管理随机图形；保存时检查 flush/close；读取时 `reserve`；文件不存在时不清空题库 |
| `ShapeFactory.cpp` | 读取图形参数时拒绝 `nan/inf` 和非正数 |
| `tests/experiment56_test.cpp` | 新增实验五、六独立验证程序 |