#include "generator/NaturalsGenerator.hpp"

NaturalsGenerator::NaturalsGenerator(int start)
    : currentValue(start)
{
}

int NaturalsGenerator::GetNext()
{
    return currentValue++;
}

bool NaturalsGenerator::HasNext() const
{
    return true;
}

OrderType NaturalsGenerator::GetOrderType() const
{
    return OrderType::Omega();
}

std::shared_ptr<Generator<int>> NaturalsGenerator::Clone() const
{
    return std::make_shared<NaturalsGenerator>(*this);
}
