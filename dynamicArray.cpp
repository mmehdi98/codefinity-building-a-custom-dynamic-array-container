#include <stdexcept>
#include <initializer_list>
#include "dynamicArray.h"

template <typename T>
DynamicArray<T>::DynamicArray()
    : data_(new T[4]), size_(0), capacity_(4){}

template <typename T>
DynamicArray<T>::DynamicArray(std::initializer_list<T> initList){
    size_ = initList.size();
    capacity_ = initList.size();
    data_ = new T[capacity_];
    
    std::size_t j = 0;
    for (auto it = initList.begin(); it != initList.end(); ++it)
        data_[j++] = *it;
}

template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray& other)
    : size_(other.getsize()), capacity_(other.getcapacity()), data_(new T[other.getcapacity()])
{
    std::size_t j = 0;
    for (T& value:other)
        data_[j++] = value;
}

template <typename T>
DynamicArray<T>::~DynamicArray(){
    delete[] data_;
}

template <typename T>
T& DynamicArray<T>::operator[](std::size_t i){
    return data_[i];
}

template <typename T>
const T& DynamicArray<T>::operator[](std::size_t i) const{
    return data_[i];
}

template <typename T>
T& DynamicArray<T>::at(std::size_t i){
    if (i >= size_) {
        throw std::out_of_range ("index out of bounds\n");
    }
    return data_[i];
}

template <typename T>
const T& DynamicArray<T>::at(std::size_t i) const{
    if (i >= size_) {
        throw std::out_of_range ("index out of bounds\n");
    }
    return data_[i];
}

template <typename T>
void DynamicArray<T>::push_back(const T& value){
    if (size_+1 > capacity_){
        resize_(capacity_*2);
    }
    data_[size_] = value;
    ++size_;
}

template <typename T>
void DynamicArray<T>::pop_back(){
    if (size_ == 0)
        return;
    --size_;
}

template <typename T>
void DynamicArray<T>::insert(std::size_t index, const T& value){
    if (index < 0 || index > size_) 
        throw std::out_of_range("index out of bounds");
    
    if (size_ == capacity_)
        resize_(capacity_*2);

    for (std::size_t i = size_; i > index; --i)
        data_[i] = data_[i-1];

    data_[index] = value;
    ++size_;
}


template <typename T>
void DynamicArray<T>::erase(std::size_t index){
    if (index < 0 || index >= size_) 
        throw std::out_of_range("index out of bounds");

    for (std::size_t i = index; i < size_-1; ++i)
        data_[i] = data_[i+1];

    --size_;
}

template <typename T>
void DynamicArray<T>::clear(){
    size_ = 0;
}

template <typename T>
void DynamicArray<T>::resize_(std::size_t new_capacity){
    T* new_data = new T[new_capacity];

    for(int i=0; i < size_; ++i)
        new_data[i] = data_[i];

    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

template <typename T>
std::size_t DynamicArray<T>::getSize() const{
    return size_;
}

template <typename T>
std::size_t DynamicArray<T>::getCapacity() const{
    return capacity_;
}

template <typename T>
class DynamicArray<T>::Iterator{
    T* ptr;
public:
    Iterator(T* p) : ptr(p) {}

    T& operator*() const { return *ptr; }
    Iterator& operator++() { ++ptr; return *this; }
    Iterator operator++(int) { Iterator temp = ptr; ++ptr; return temp;}
    bool operator!=(const Iterator& other) const { return ptr != other.ptr;}
    bool operator==(const Iterator& other) const { return ptr == other.ptr;}

};

template <typename T>
class DynamicArray<T>::ConstIterator{
    const T* ptr;
public:
    ConstIterator(const T* p) : ptr(p) {}

    const T& operator*() const { return *ptr; }
    ConstIterator& operator++() { ++ptr; return *this; }
    ConstIterator operator++(int) { Iterator temp = ptr; ++ptr; return temp;}
    bool operator!=(const Iterator& other) const { return ptr != other.ptr;}
    bool operator==(const Iterator& other) const { return ptr == other.ptr;}

};
