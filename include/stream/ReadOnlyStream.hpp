#ifndef READONLYSTREAM_HPP
#define READONLYSTREAM_HPP

#include <cstddef>


template <typename T>
class ReadOnlyStream
{
public:
    virtual ~ReadOnlyStream() = default;

    virtual void Open() = 0;
    virtual void Close() = 0;
    virtual T Read() = 0;
    virtual bool IsEndOfStream() const = 0;
    virtual std::size_t GetPosition() const = 0;
    virtual bool CanSeek() const = 0;
    virtual std::size_t Seek(std::size_t position) = 0;
    virtual bool CanGoBack() const = 0;
};

#endif

