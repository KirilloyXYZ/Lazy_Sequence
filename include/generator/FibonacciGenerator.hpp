#ifndef FIBONACCIGENERATOR_HPP
#define FIBONACCIGENERATOR_HPP

#include <cstddef>
#include <memory>

#include "generator/Generator.hpp"


class FibonacciGenerator : public Generator<int>
{
private:
    std::size_t currentIndex = 0;
    int previousValue = 0;
    int currentValue = 1;

public:
    int GetNext() override;
    bool HasNext() const override;
    OrderType GetOrderType() const override;
    std::shared_ptr<Generator<int>> Clone() const override;
};

#endif

