#ifndef SENSOR_CONTAINER_H
#define SENSOR_CONTAINER_H

#include "SensorException.h"
#include <algorithm>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// 模板容器类: 支持添加、查找、排序、筛选
template <typename T>
class SensorContainer {
public:
    // 添加元素
    void add(std::unique_ptr<T> item) {
        items_.push_back(std::move(item));
    }

    // 按索引访问
    T& operator[](size_t index) {
        if (index >= items_.size()) {
            throw SensorException("索引越界: " + std::to_string(index));
        }
        return *items_[index];
    }

    const T& operator[](size_t index) const {
        if (index >= items_.size()) {
            throw SensorException("索引越界: " + std::to_string(index));
        }
        return *items_[index];
    }

    // 按 ID 查找
    T* findById(const std::string& id) {
        for (const auto& item : items_) {
            if (item->getId() == id) return item.get();
        }
        return nullptr;
    }

    // 按条件筛选, 返回满足条件的元素指针列表
    std::vector<T*> filter(std::function<bool(const T&)> predicate) {
        std::vector<T*> result;
        for (const auto& item : items_) {
            if (predicate(*item)) {
                result.push_back(item.get());
            }
        }
        return result;
    }

    // 按条件排序
    void sort(std::function<bool(const T&, const T&)> comparator) {
        std::sort(items_.begin(), items_.end(),
                  [&comparator](const std::unique_ptr<T>& a,
                                const std::unique_ptr<T>& b) {
                      return comparator(*a, *b);
                  });
    }

    // 获取大小
    size_t size() const { return items_.size(); }

    // 是否为空
    bool empty() const { return items_.empty(); }

    // 清空
    void clear() { items_.clear(); }

    // 输出所有元素
    void printAll() const {
        for (size_t i = 0; i < items_.size(); ++i) {
            std::cout << "  " << (i + 1) << ". " << *items_[i] << "\n";
        }
    }

    // 迭代器支持
    auto begin() { return items_.begin(); }
    auto end() { return items_.end(); }
    auto begin() const { return items_.begin(); }
    auto end() const { return items_.end(); }

private:
    std::vector<std::unique_ptr<T>> items_;
};

#endif
