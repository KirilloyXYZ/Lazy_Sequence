#ifndef SEQUENCEWRITEONLYSTREAM_HPP
#define SEQUENCEWRITEONLYSTREAM_HPP

#include <cstddef>
#include <memory>

#include "core/DynamicArray.hpp"
#include "core/Exceptions.hpp"
#include "sequence/LazySequence.hpp"
#include "stream/WriteOnlyStream.hpp"


template <typename T>
class SequenceWriteOnlyStream : public WriteOnlyStream<T>
{
private:
    DynamicArray<T> items;
    bool isOpen = false;

    void EnsureOpen() const
    {
        if (!isOpen)
        {
            throw InvalidOperationException("Stream is not open.");
        }
    }

public:
    void Open() override
    {
        isOpen = true;
    }

    void Close() override
    {
        isOpen = false;
    }

    std::size_t Write(const T& item) override
    {
        EnsureOpen();
        items.PushBack(item);
        return items.GetSize();
    }

    std::size_t GetPosition() const override
    {
        return items.GetSize();
    }

    std::shared_ptr<LazySequence<T>> ToSequence() const
    {
        return std::make_shared<LazySequence<T>>(items);
    }
};

#endif

