#pragma once

#include <base.hpp>

// python-like deque
template <class T, class Allocator = std::allocator<T>>
class dq : public std::deque<T, Allocator> {
    using Base = std::deque<T, Allocator>;

  public:
    using Base::Base;

    void append(const T &x) { this->push_back(x); }
    void append(T &&x) { this->push_back(std::move(x)); }
    void appendleft(const T &x) { this->push_front(x); }
    void appendleft(T &&x) { this->push_front(std::move(x)); }

    T pop_back() {
        if (this->empty()) {
            throw std::out_of_range("mydeque::pop_back(): empty deque");
        }

        T value = std::move(this->back());
        Base::pop_back();

        return value;
    }

    T pop_front() {
        if (this->empty()) {
            throw std::out_of_range("mydeque::pop_front(): empty deque");
        }

        T value = std::move(this->front());
        Base::pop_front();

        return value;
    }
    T pop() { return pop_back(); }
    T popleft() { return pop_front(); }
};
