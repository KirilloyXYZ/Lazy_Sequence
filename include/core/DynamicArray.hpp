#ifndef DYNAMICARRAY_HPP
#define DYNAMICARRAY_HPP

#include <cstddef>

#include "core/Exceptions.hpp"

template <typename T>
class DynamicArray
{
private:
    T* items;
    std::size_t size;
    std::size_t capacity;

    void Reallocate(std::size_t newCapacity);
    void EnsureCapacity(std::size_t minCapacity);

public:
    DynamicArray();
    DynamicArray(const T* sourceItems, std::size_t count);
    DynamicArray(const DynamicArray<T>& other);
    ~DynamicArray();

    DynamicArray<T>& operator=(const DynamicArray<T>& other);

    const T& Get(std::size_t index) const;
    std::size_t GetSize() const;
    void Reserve(std::size_t newCapacity);
    void PushBack(const T& value);
    void InsertAt(std::size_t index, const T& value);
    bool IsEmpty() const;

    T& operator[](std::size_t index);
};

template <typename T>
DynamicArray<T>::DynamicArray()
    : items(nullptr), size(0), capacity(0)
{
}

template <typename T>
DynamicArray<T>::DynamicArray(const T* sourceItems, std::size_t count)
    : items(nullptr), size(count), capacity(count)
{
    if (sourceItems == nullptr && count > 0)
    {
        throw InvalidOperationException("DynamicArray constructor: null items with positive count.");
    }

    if (capacity > 0)
    {
        items = new T[capacity];
        for (std::size_t index = 0; index < size; ++index)
        {
            items[index] = sourceItems[index];
        }
    }
}

template <typename T>
DynamicArray<T>::DynamicArray(const DynamicArray<T>& other)
    : items(nullptr), size(other.size), capacity(other.capacity)
{
    if (capacity > 0)
    {
        items = new T[capacity];
        for (std::size_t index = 0; index < size; ++index)
        {
            items[index] = other.items[index];
        }
    }
}

template <typename T>
DynamicArray<T>::~DynamicArray()
{
    delete[] items;
}

template <typename T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray<T>& other)
{
    if (this == &other)
    {
        return *this;
    }

    delete[] items;
    items = nullptr;
    size = other.size;
    capacity = other.capacity;

    if (capacity > 0)
    {
        items = new T[capacity];
        for (std::size_t index = 0; index < size; ++index)
        {
            items[index] = other.items[index];
        }
    }
    return *this;
}

template <typename T>
const T& DynamicArray<T>::Get(std::size_t index) const
{
    if (index >= size)
    {
        throw IndexOutOfRangeException("DynamicArray::Get: index is out of range.");
    }
    return items[index];
}

template <typename T>
std::size_t DynamicArray<T>::GetSize() const
{
    return size;
}

template <typename T>
void DynamicArray<T>::Reserve(std::size_t newCapacity)
{
    EnsureCapacity(newCapacity);
}

template <typename T>
void DynamicArray<T>::PushBack(const T& value)
{
    EnsureCapacity(size + 1);
    items[size] = value;
    ++size;
}

template <typename T>
void DynamicArray<T>::InsertAt(std::size_t index, const T& value)
{
    if (index > size)
    {
        throw IndexOutOfRangeException("DynamicArray::InsertAt: index is out of range.");
    }

    EnsureCapacity(size + 1);
    for (std::size_t current = size; current > index; --current)
    {
        items[current] = items[current - 1];
    }
    items[index] = value;
    ++size;
}

template <typename T>
bool DynamicArray<T>::IsEmpty() const
{
    return size == 0;
}

template <typename T>
T& DynamicArray<T>::operator[](std::size_t index)
{
    return items[index];
}

template <typename T>
void DynamicArray<T>::Reallocate(std::size_t newCapacity)
{
    T* newItems = nullptr;

    if (newCapacity > 0)
    {
        newItems = new T[newCapacity];
        const std::size_t elementsToCopy = size < newCapacity ? size : newCapacity;
        for (std::size_t index = 0; index < elementsToCopy; ++index)
        {
            newItems[index] = items[index];
        }
        size = elementsToCopy;
    }
    else
    {
        size = 0;
    }

    delete[] items;
    items = newItems;
    capacity = newCapacity;
}

template <typename T>
void DynamicArray<T>::EnsureCapacity(std::size_t minCapacity)
{
    if (minCapacity <= capacity)
    {
        return;
    }

    std::size_t newCapacity = capacity == 0 ? 1 : capacity;
    while (newCapacity < minCapacity)
    {
        newCapacity *= 2;
    }

    Reallocate(newCapacity);
}

#endif
