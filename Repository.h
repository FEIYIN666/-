#pragma once

#include <cstddef>
#include <utility>
#include <vector>

// 类模板 Repository<T>：用 vector 组织一组同类型对象。
// 对应实验五“模板和 vector 容器的使用”：
//   - Repository 是类模板，T 可以是 Question 等任意类型；
//   - 内部用 vector 存放对象，容量可以随元素个数自动增长，
//     解决了普通对象数组“容量固定、增删不便”的弊端；
//   - 封装了 push_back、emplace_back、size、begin、end、erase、clear
//     等 vector 常用操作，便于题库统一管理题目对象。
//
// 实验五思考：这里存放的是对象本身（vector<Question>），对象随容器扩容、
// 删除自动构造/拷贝/移动/析构；如果存放 Shape*，虽然能把基类和派生类
// 对象统一到一个容器中，但必须手动 delete，容易造成内存泄漏。
template <typename T>
class Repository
{
public:
    using iterator = typename std::vector<T>::iterator;
    using const_iterator = typename std::vector<T>::const_iterator;

    // 在末尾追加一个对象（vector::push_back）
    T& add(const T& value)
    {
        m_items.push_back(value);
        return m_items.back();
    }

    T& add(T&& value)
    {
        m_items.push_back(std::move(value));
        return m_items.back();
    }

    // 在末尾原地构造一个对象（vector::emplace_back），少一次拷贝/移动
    template <typename... Args>
    T& emplace(Args&&... args)
    {
        m_items.emplace_back(std::forward<Args>(args)...);
        return m_items.back();
    }

    // 删除迭代器 position 指向的对象，返回被删元素的下一个位置（vector::erase）
    iterator erase(iterator position)
    {
        return m_items.erase(position);
    }

    // 删除 [first, last) 区间内的对象，返回删除后区间的下一个位置
    iterator erase(iterator first, iterator last)
    {
        return m_items.erase(first, last);
    }

    // 删除下标为 index 的对象（内部调用 vector::erase），后面的元素自动前移
    bool removeAt(std::size_t index)
    {
        if (index >= m_items.size())
        {
            return false;
        }
        erase(m_items.begin() + static_cast<std::ptrdiff_t>(index));
        return true;
    }

    // 预留容量（vector::reserve），批量读取题目时可减少反复扩容
    void reserve(std::size_t count)
    {
        m_items.reserve(count);
    }

    // 清空所有对象（vector::clear）
    void clear() noexcept
    {
        m_items.clear();
    }

    // 当前对象个数（vector::size）
    std::size_t size() const noexcept
    {
        return m_items.size();
    }

    bool empty() const noexcept
    {
        return m_items.empty();
    }

    // 下标访问
    T& operator[](std::size_t index)
    {
        return m_items[index];
    }

    const T& operator[](std::size_t index) const
    {
        return m_items[index];
    }

    T& at(std::size_t index)
    {
        return m_items.at(index);
    }

    const T& at(std::size_t index) const
    {
        return m_items.at(index);
    }

    // 迭代器接口（vector::begin / vector::end），支持范围 for 和算法
    iterator begin() noexcept
    {
        return m_items.begin();
    }

    iterator end() noexcept
    {
        return m_items.end();
    }

    const_iterator begin() const noexcept
    {
        return m_items.begin();
    }

    const_iterator end() const noexcept
    {
        return m_items.end();
    }

    const_iterator cbegin() const noexcept
    {
        return m_items.cbegin();
    }

    const_iterator cend() const noexcept
    {
        return m_items.cend();
    }

private:
    std::vector<T> m_items; // vector 容器：动态数组，自动管理容量
};
