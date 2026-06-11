#ifndef SEQUENCEALGORITHMS_HPP
#define SEQUENCEALGORITHMS_HPP

#include <cstddef>

#include "sequence/Sequence.hpp"


template <typename T, typename Accumulator, typename Operation>
Accumulator Reduce(const Sequence<T>& sequence, Accumulator initialValue, Operation operation)
    {
    Accumulator result = initialValue;
    const std::size_t count = sequence.GetCount();
    for (std::size_t index = 0; index < count; ++index)
    {
        result = operation(result, sequence.Get(index));
    }

    return result;
}

template <typename T, typename Accumulator, typename Operation>
Accumulator ReduceFirst(const Sequence<T>& sequence, std::size_t count, Accumulator initialValue, Operation operation)
    {
    Accumulator result = initialValue;
    for (std::size_t index = 0; index < count; ++index)
    {
        result = operation(result, sequence.Get(index));
    }

    return result;
}

#endif

