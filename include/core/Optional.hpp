#ifndef OPTIONAL_HPP
#define OPTIONAL_HPP

#include "core/Exceptions.hpp"


template <typename T>
class Optional // тип , говорящий о том , есть ли значение или нет ( нужен например для OnlineStatistics, так как нельзя просто вернуть 0 так как 0 может быть настоящим результатом)
{
private:
    bool hasValue; // есть ли значение ? 
    T value; // само значение 

public:
    Optional()
        : hasValue(false), value()
    {
    }

    explicit Optional(const T& sourceValue)
        : hasValue(true), value(sourceValue)
    {
    }

    static Optional<T> Some(const T& sourceValue) // static: метод принадлежит классу, а не конкретному объекту. То есть это способ создать обьект , и он не должен требовать уже существующего Optional
    {
        return Optional<T>(sourceValue);
    }

    static Optional<T> None()
    {
        return Optional<T>();
    }

    bool HasValue() const
    {
        return hasValue;
    }

    const T& Value() const
    {
        if (!hasValue)
        {
            throw InvalidOperationException("Optional has no value.");
        }
        return value;
    }

};

#endif
