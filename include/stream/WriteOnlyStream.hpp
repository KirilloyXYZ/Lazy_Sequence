#ifndef WRITEONLYSTREAM_HPP
#define WRITEONLYSTREAM_HPP

#include <cstddef>


template <typename T>
class WriteOnlyStream
{
public:
    virtual ~WriteOnlyStream() = default;

    virtual void Open() = 0;
    virtual void Close() = 0;
    virtual std::size_t Write(const T& item) = 0;
    virtual std::size_t GetPosition() const = 0;
};

#endif

