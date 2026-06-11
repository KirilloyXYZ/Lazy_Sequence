#ifndef ORDINAL_HPP
#define ORDINAL_HPP

#include <cstddef>

#include "core/Optional.hpp"


class Ordinal
{
private:
    std::size_t block;
    std::size_t offset;

public:
    Ordinal();
    Ordinal(std::size_t blockValue, std::size_t offsetValue);

    static Ordinal FromFinite(std::size_t index);

    std::size_t GetBlock() const;
    std::size_t GetOffset() const;
    bool IsFinite() const;
    Optional<Ordinal> Predecessor() const;
    Ordinal Add(const Ordinal& other) const;
    Ordinal SubtractPrefix(const Ordinal& prefix) const;

    bool operator==(const Ordinal& other) const;
    bool operator<(const Ordinal& other) const;
    bool operator>(const Ordinal& other) const;
    bool operator>=(const Ordinal& other) const;
};

#endif

