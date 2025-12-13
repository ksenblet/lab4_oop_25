#pragma once

#include <memory>
#include <stdexcept>
#include <utility>

template <typename T>
class Array {
public:
    Array();
    Array(const Array& other);
    Array(Array&& other) noexcept;
    Array<T>& operator=(Array&& other) noexcept; //мув
    ~Array() noexcept = default;

    void push(const T& t);
    void erase(int index);

    T& operator[](int index);
    const T& operator[](int index) const;

    size_t getSize() const;
    size_t getCapacity() const;
    bool isEmpty() const;

private:
    size_t size{0};
    size_t capacity{2};
    std::shared_ptr<T[]> data;
    void resize(size_t newC);
    static constexpr auto deleter = [](T* ptr) { delete[] ptr; };
};

#include "array.ipp"