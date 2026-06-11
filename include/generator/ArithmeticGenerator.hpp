#ifndef ARITHMETICGENERATOR_HPP
#define ARITHMETICGENERATOR_HPP

#include <memory>

#include "generator/Generator.hpp"


template <typename T>
class ArithmeticGenerator : public Generator<T>
{
private:
    T currentValue;
    T stepValue;

public:
    ArithmeticGenerator(T start, T difference)
        : currentValue(start), stepValue(difference)
    {
    }

    T GetNext() override
    {
        const T value = currentValue;
        currentValue = currentValue + stepValue;
        return value;
    }

    bool HasNext() const override
    {
        return true;
    }

    OrderType GetOrderType() const override
    {
        return OrderType::Omega();
    }

    std::shared_ptr<Generator<T>> Clone() const override
    {
        return std::make_shared<ArithmeticGenerator<T>>(*this);
    }
};

#endif

