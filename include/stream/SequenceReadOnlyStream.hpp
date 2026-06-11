#ifndef SEQUENCEREADONLYSTREAM_HPP
#define SEQUENCEREADONLYSTREAM_HPP

#include <cstddef>
#include <memory>

#include "core/Exceptions.hpp"
#include "core/Optional.hpp"
#include "sequence/Sequence.hpp"
#include "stream/ReadOnlyStream.hpp"


template <typename T>
class SequenceReadOnlyStream : public ReadOnlyStream<T>
{
private:
    std::shared_ptr<Sequence<T>> sequence;
    std::size_t readLimit;
    std::size_t position = 0;
    bool isOpen = false;

    std::size_t ResolveLimit(const Optional<std::size_t>& requestedLimit) const
    {
        if (!sequence)
        {
            throw InvalidOperationException("SequenceReadOnlyStream requires a non-null sequence.");
        }

        if (requestedLimit.HasValue())
        {
            const std::size_t limit = requestedLimit.Value();
            try
            {
                const std::size_t sequenceCount = sequence->GetCount();
                return limit < sequenceCount ? limit : sequenceCount;
            }
            catch (const InvalidOperationException&)
            {
                return limit;
            }
        }

        return sequence->GetCount();
    }

    void EnsureOpen() const
    {
        if (!isOpen)
        {
            throw InvalidOperationException("Stream is not open.");
        }
    }

public:
    explicit SequenceReadOnlyStream(std::shared_ptr<Sequence<T>> sourceSequence)
        : sequence(sourceSequence), readLimit(ResolveLimit(Optional<std::size_t>::None()))
    {
    }

    SequenceReadOnlyStream(std::shared_ptr<Sequence<T>> sourceSequence, std::size_t requestedReadLimit)
        : sequence(sourceSequence),
          readLimit(ResolveLimit(Optional<std::size_t>::Some(requestedReadLimit)))
    {
    }

    void Open() override
    {
        isOpen = true;
    }

    void Close() override
    {
        isOpen = false;
    }

    T Read() override
    {
        EnsureOpen();
        if (IsEndOfStream())
        {
            throw EndOfStreamException("Cannot read past end of stream.");
        }

        const T value = sequence->Get(position);
        ++position;
        return value;
    }

    bool IsEndOfStream() const override
    {
        return position >= readLimit;
    }

    std::size_t GetPosition() const override
    {
        return position;
    }

    bool CanSeek() const override
    {
        return true;
    }

    std::size_t Seek(std::size_t newPosition) override
    {
        EnsureOpen();
        if (newPosition > readLimit)
        {
            throw IndexOutOfRangeException("Stream seek position is out of range.");
        }

        position = newPosition;
        return position;
    }

    bool CanGoBack() const override
    {
        return true;
    }
};

#endif

