#ifndef ARRAYSEQUENCE_HPP
#define ARRAYSEQUENCE_HPP

#include <cstddef>
#include <memory>

#include "core/DynamicArray.hpp"
#include "core/Exceptions.hpp"
#include "sequence/Sequence.hpp"

template <typename T>
class ArraySequence : public Sequence<T>
{
private:
    DynamicArray<T> items;

public:
    ArraySequence();
    explicit ArraySequence(const DynamicArray<T>& items);
    ArraySequence(const T* items, std::size_t count);

    T GetFirst() const override;
    T GetLast() const override;
    T Get(std::size_t index) const override;
    std::size_t GetCount() const override;
    std::shared_ptr<Sequence<T>> Clone() const override;

    std::shared_ptr<ArraySequence<T>> Append(const T& item) const;
    std::shared_ptr<ArraySequence<T>> Prepend(const T& item) const;
    std::shared_ptr<ArraySequence<T>> InsertAt(const T& item, std::size_t index) const;
    std::shared_ptr<ArraySequence<T>> GetSubsequence(std::size_t startIndex, std::size_t endIndex) const;
};

template <typename T>
ArraySequence<T>::ArraySequence()
    : items()
{
}

template <typename T>
ArraySequence<T>::ArraySequence(const DynamicArray<T>& sourceItems)
    : items(sourceItems)
{
}

template <typename T>
ArraySequence<T>::ArraySequence(const T* sourceItems, std::size_t count)
    : items(sourceItems, count)
{
}

template <typename T>
T ArraySequence<T>::GetFirst() const
{
    if (items.IsEmpty())
    {
        throw EmptySequenceException("ArraySequence::GetFirst: sequence is empty.");
    }

    return items.Get(0);
}

template <typename T>
T ArraySequence<T>::GetLast() const
{
    if (items.IsEmpty())
    {
        throw EmptySequenceException("ArraySequence::GetLast: sequence is empty.");
    }

    return items.Get(items.GetSize() - 1);
}

template <typename T>
T ArraySequence<T>::Get(std::size_t index) const
{
    return items.Get(index);
}

template <typename T>
std::size_t ArraySequence<T>::GetCount() const
{
    return items.GetSize();
}

template <typename T>
std::shared_ptr<Sequence<T>> ArraySequence<T>::Clone() const
{
    return std::make_shared<ArraySequence<T>>(*this);
}

template <typename T>
std::shared_ptr<ArraySequence<T>> ArraySequence<T>::Append(const T& item) const
{
    DynamicArray<T> result(items);
    result.PushBack(item);
    return std::make_shared<ArraySequence<T>>(result);
}

template <typename T>
std::shared_ptr<ArraySequence<T>> ArraySequence<T>::Prepend(const T& item) const
{
    DynamicArray<T> result;
    result.Reserve(items.GetSize() + 1);
    result.PushBack(item);

    for (std::size_t index = 0; index < items.GetSize(); ++index)
    {
        result.PushBack(items.Get(index));
    }

    return std::make_shared<ArraySequence<T>>(result);
}

template <typename T>
std::shared_ptr<ArraySequence<T>> ArraySequence<T>::InsertAt(const T& item, std::size_t index) const
    {
    if (index > items.GetSize())
    {
        throw IndexOutOfRangeException("ArraySequence::InsertAt: index is out of range.");
    }

    DynamicArray<T> result(items);
    result.InsertAt(index, item);
    return std::make_shared<ArraySequence<T>>(result);
}

template <typename T>
std::shared_ptr<ArraySequence<T>> ArraySequence<T>::GetSubsequence(std::size_t startIndex, std::size_t endIndex) const
    {
    if (startIndex > endIndex)
    {
        throw InvalidOperationException("ArraySequence::GetSubsequence: start index cannot be greater than end index.");
    }

    if (endIndex >= items.GetSize())
    {
        throw IndexOutOfRangeException("ArraySequence::GetSubsequence: index is out of range.");
    }

    DynamicArray<T> result;
    result.Reserve(endIndex - startIndex + 1);
    for (std::size_t index = startIndex; index <= endIndex; ++index)
    {
        result.PushBack(items.Get(index));
    }

    return std::make_shared<ArraySequence<T>>(result);
}

#endif
