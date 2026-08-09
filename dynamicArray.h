#pragma once
#include <cstddef> // required for std::size_t

template <typename T> class DynamicArray {
public:
    DynamicArray();
    DynamicArray(std::initializer_list<T> initList);
    DynamicArray(const DynamicArray& other);
    ~DynamicArray();
    T& operator[](std::size_t i);
    const T& operator[](std::size_t i) const;
    T& at(std::size_t i);
    const T& at(std::size_t i) const;
    std::size_t getSize() const;
    std::size_t getCapacity() const;
    void push_back(const T& value);
    void pop_back();
    void insert(std::size_t index, const T& value);
    void erase(std::size_t index);
    void clear();
    class Iterator;
    Iterator begin() { return data_; }
    Iterator end() { return data_ + size_;}
    class ConstIterator;
    ConstIterator begin() const { return data_; }
    ConstIterator end() const { return data_ + size_; }
    
private:
    std::size_t capacity_;
    std::size_t size_;
    T* data_;
    void resize_(std::size_t new_capacity);
};
