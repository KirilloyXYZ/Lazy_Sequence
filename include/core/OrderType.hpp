#ifndef ORDERTYPE_HPP
#define ORDERTYPE_HPP

#include <cstddef>
#include <string>

#include "core/Exceptions.hpp"
#include "core/Ordinal.hpp"

class OrderType
{
private:
    OrderType(bool sourceKnown, const Ordinal& sourceOrdinal);

    bool known;
    Ordinal ordinal;

public:
    static OrderType Known(const Ordinal& value);
    static OrderType Finite(std::size_t value);
    static OrderType Omega();
    static OrderType OmegaPlusFinite(std::size_t finiteTail);
    static OrderType OmegaTimes(std::size_t blockCount);
    static OrderType Unknown();

    bool IsKnown() const;
    bool IsUnknown() const;
    Ordinal GetOrdinal() const;
    OrderType Concatenate(const OrderType& other) const;
    bool HasLast() const;
    Ordinal GetLastOrdinal() const;
    std::string ToString() const;

    friend bool operator==(const OrderType& left, const OrderType& right);
};

#endif
