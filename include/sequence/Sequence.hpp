#ifndef SEQUENCE_HPP
#define SEQUENCE_HPP

#include <cstddef>
#include <memory>


template <typename T>
class Sequence
{
public:
    virtual ~Sequence() = default;

    virtual T GetFirst() const = 0;
    virtual T GetLast() const = 0;
    virtual T Get(std::size_t index) const = 0;
    virtual std::size_t GetCount() const = 0;
    virtual std::shared_ptr<Sequence<T>> Clone() const = 0;
};

#endif

