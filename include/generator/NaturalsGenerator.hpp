#ifndef NATURALSGENERATOR_HPP
#define NATURALSGENERATOR_HPP

#include <memory>

#include "generator/Generator.hpp"


class NaturalsGenerator : public Generator<int>
{
private:
    int currentValue;

public:
    explicit NaturalsGenerator(int start = 0);

    int GetNext() override;
    bool HasNext() const override;
    OrderType GetOrderType() const override;
    std::shared_ptr<Generator<int>> Clone() const override;
};

#endif

