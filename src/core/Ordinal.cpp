#include "core/Ordinal.hpp"
#include "core/Exceptions.hpp"

Ordinal::Ordinal()
    : block(0), offset(0)
{
}

Ordinal::Ordinal(std::size_t blockValue, std::size_t offsetValue)
    : block(blockValue), offset(offsetValue)
{
}

Ordinal Ordinal::FromFinite(std::size_t index)
{
    return Ordinal(0, index);
}

std::size_t Ordinal::GetBlock() const
{
    return block;
}

std::size_t Ordinal::GetOffset() const
{
    return offset;
}

bool Ordinal::IsFinite() const
{
    return block == 0;
}

Optional<Ordinal> Ordinal::Predecessor() const
{
    if (offset == 0)
    {
        return Optional<Ordinal>::None();
    }
    return Optional<Ordinal>::Some(Ordinal(block, offset - 1));
}

Ordinal Ordinal::Add(const Ordinal& other) const
{
    if (other.IsFinite())
    {
        return Ordinal(block, offset + other.offset);
    }
    return Ordinal(block + other.block, other.offset);
}

Ordinal Ordinal::SubtractPrefix(const Ordinal& prefix) const
{
    if (*this < prefix)
    {
        throw IndexOutOfRangeException("Ordinal is inside prefix.");
    }

    if (prefix.IsFinite())
    {
        if (IsFinite())
        {
            return Ordinal::FromFinite(offset - prefix.offset);
        }
        return *this;
    }

    if (block == prefix.block)
    {
        return Ordinal::FromFinite(offset - prefix.offset);
    }

    return Ordinal(block - prefix.block, offset);
}
// Переводит глобальный индекс элемента в сконкатенированной последовательности
// в локальный индекс этого же элемента внутри правой части.
// В качестве prefix передаётся длина левой части.
// Например: (omega + 1).SubtractPrefix(omega) вернёт 1.

bool Ordinal::operator==(const Ordinal& other) const
{
    return block == other.block && offset == other.offset;
}

bool Ordinal::operator<(const Ordinal& other) const
{
    if (block != other.block)
    {
        return block < other.block;
    }
    return offset < other.offset;
}

bool Ordinal::operator>(const Ordinal& other) const
{
    return other < *this;
}

bool Ordinal::operator>=(const Ordinal& other) const
{
    return !(*this < other);
}
