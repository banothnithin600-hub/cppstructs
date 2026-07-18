#pragma once
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <initializer_list>

namespace cs {

template <typename T, typename Compare = std::greater<T>>
class MinHeap {
public:
    MinHeap() = default;

    MinHeap(std::initializer_list<T> items) : data_(items) {
        std::make_heap(data_.begin(), data_.end(), comp_);
    }

    void push(const T& value) {
        data_.push_back(value);
        std::push_heap(data_.begin(), data_.end(), comp_);
    }

    T pop() {
        if (empty()) throw std::out_of_range("MinHeap: pop from empty heap");
        std::pop_heap(data_.begin(), data_.end(), comp_);
        T top = std::move(data_.back());
        data_.pop_back();
        return top;
    }

    const T& peek() const {
        if (empty()) throw std::out_of_range("MinHeap: peek on empty heap");
        return data_.front();
    }

    bool empty() const { return data_.empty(); }
    std::size_t size() const { return data_.size(); }

private:
    std::vector<T> data_;
    Compare comp_{}; // min-heap: comp_(a, b) means a "worse" than b for std::*_heap's max convention
};

} // namespace cs
