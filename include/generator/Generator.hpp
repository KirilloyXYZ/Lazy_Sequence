#ifndef GENERATOR_HPP
#define GENERATOR_HPP

#include <memory>

#include "core/OrderType.hpp"

template <typename T>
class Generator
{
public:
    virtual ~Generator() = default;

    virtual T GetNext() = 0;
    virtual bool HasNext() const = 0;
    virtual OrderType GetOrderType() const = 0;
    virtual std::shared_ptr<Generator<T>> Clone() const = 0;
};

#endif

