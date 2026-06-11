#include "core/OrderType.hpp"

OrderType OrderType::Known(const Ordinal& value)
{
    return OrderType(true, value);
}

OrderType OrderType::Finite(std::size_t value)
{
    return Known(Ordinal::FromFinite(value));
}

OrderType OrderType::Omega()
{
    return Known(Ordinal(1, 0));
}

OrderType OrderType::OmegaPlusFinite(std::size_t finiteTail)
{
    return Known(Ordinal(1, finiteTail));
}

OrderType OrderType::OmegaTimes(std::size_t blockCount)
{
    return Known(Ordinal(blockCount, 0));
}

OrderType OrderType::Unknown()
{
    return OrderType(false, Ordinal::FromFinite(0));
}

bool OrderType::IsKnown() const
{
    return known;
}

bool OrderType::IsUnknown() const
{
    return !known;
}

Ordinal OrderType::GetOrdinal() const
{
    if (!known)
    {
        throw InvalidOperationException("Order type is unknown.");
    }
    return ordinal;
}

OrderType OrderType::Concatenate(const OrderType& other) const
{
    if (IsUnknown() || other.IsUnknown())
    {
        return Unknown();
    }
    return Known(ordinal.Add(other.ordinal));
}

bool OrderType::HasLast() const
{
    if (IsUnknown())
    {
        return false;
    }
    return ordinal.Predecessor().HasValue();
}

Ordinal OrderType::GetLastOrdinal() const
{
    if (IsUnknown())
    {
        throw InvalidOperationException("Order type has no last element.");
    }

    const Optional<Ordinal> last = ordinal.Predecessor();
    if (!last.HasValue())
    {
        throw InvalidOperationException("Order type has no last element.");
    }
    return last.Value();
}

std::string OrderType::ToString() const
{
    if (IsUnknown())
    {
        return "Unknown";
    }

    if (ordinal.IsFinite())
    {
        return "Finite(" + std::to_string(ordinal.GetOffset()) + ")";
    }

    if (ordinal.GetBlock() == 1 && ordinal.GetOffset() == 0)
    {
        return "Omega";
    }

    if (ordinal.GetBlock() == 1)
    {
        return "OmegaPlusFinite(" + std::to_string(ordinal.GetOffset()) + ")";
    }

    if (ordinal.GetOffset() == 0)
    {
        return "OmegaTimes(" + std::to_string(ordinal.GetBlock()) + ")";
    }

    return "OmegaTimesPlusFinite("
        + std::to_string(ordinal.GetBlock()) + ", "
        + std::to_string(ordinal.GetOffset()) + ")";
}

bool operator==(const OrderType& left, const OrderType& right)
{
    return left.known == right.known && left.ordinal == right.ordinal;
}

OrderType::OrderType(bool sourceKnown, const Ordinal& sourceOrdinal)
    : known(sourceKnown), ordinal(sourceOrdinal)
{
}
