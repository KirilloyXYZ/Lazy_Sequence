#include "generator/FibonacciGenerator.hpp"

int FibonacciGenerator::GetNext()
{
    if (currentIndex == 0)
    {
        ++currentIndex;
        return 0;
    }

    if (currentIndex == 1)
    {
        ++currentIndex;
        return 1;
    }

    const int next = previousValue + currentValue;
    previousValue = currentValue;
    currentValue = next;
    ++currentIndex;
    return next;
}

bool FibonacciGenerator::HasNext() const
{
    return true;
}

OrderType FibonacciGenerator::GetOrderType() const
{
    return OrderType::Omega();
}

std::shared_ptr<Generator<int>> FibonacciGenerator::Clone() const
{
    return std::make_shared<FibonacciGenerator>(*this);
}
