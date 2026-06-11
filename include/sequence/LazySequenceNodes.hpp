#ifndef LAZYSEQUENCENODES_HPP
#define LAZYSEQUENCENODES_HPP

#include <cstddef>
#include <functional>
#include <memory>
#include <utility>

#include "core/DynamicArray.hpp"
#include "core/Exceptions.hpp"
#include "core/Ordinal.hpp"
#include "core/OrderType.hpp"
#include "generator/Generator.hpp"


template <typename T>
class LazyNode
{
public:
    virtual ~LazyNode() = default;

    virtual T Get(const Ordinal& index) const = 0;
    virtual OrderType GetOrderType() const = 0;
    virtual std::shared_ptr<LazyNode<T>> Clone() const = 0;
    virtual std::size_t GetMaterializedCount() const = 0;
};

template <typename T>
class MemoizedLazyNode : public LazyNode<T>
{
private:
    struct CacheEntry
    {
        Ordinal index;
        T value = T();
    };

    mutable DynamicArray<CacheEntry> cache; // mutable для того чтобы константный метод Get мог добавлять элементы в cache 

protected:
    virtual T Compute(const Ordinal& index) const = 0;

    void CopyCacheTo(MemoizedLazyNode<T>& target) const
    {
        target.cache = cache;
    }

public:
    T Get(const Ordinal& index) const override
    {
        for (std::size_t cacheIndex = 0; cacheIndex < cache.GetSize(); ++cacheIndex)
        {
            if (cache[cacheIndex].index == index)
            {
                return cache[cacheIndex].value;
            }
        }

        const T value = Compute(index);
        cache.PushBack(CacheEntry{index, value});
        return value;
    }

    std::size_t GetMaterializedCount() const override
    {
        return cache.GetSize();
    }
};

template <typename T>
void EnsureLazyNodeIndexInOrder(const std::shared_ptr<LazyNode<T>>& node, const Ordinal& index)
{
    if (!node)
    {
        throw InvalidOperationException("Lazy node is null.");
    }

    const OrderType orderType = node->GetOrderType();
    if (orderType.IsKnown() && index >= orderType.GetOrdinal())
    {
        throw IndexOutOfRangeException("Sequence index is out of range.");
    }
}

template <typename T>
T GetLazyNodeValue(const std::shared_ptr<LazyNode<T>>& node, const Ordinal& index)
{
    EnsureLazyNodeIndexInOrder(node, index);
    return node->Get(index);
}

inline OrderType GetSliceFromOrderType(const OrderType& sourceOrder, const Ordinal& startIndex) // вычисляет OrderType для "хвоста" начиная с какого-то индекса ( нужно для SliceFrom) 
{
    if (sourceOrder.IsUnknown())
    {
        return OrderType::Unknown();
    }

    const Ordinal sourceLength = sourceOrder.GetOrdinal();
    if (startIndex > sourceLength)
    {
        throw IndexOutOfRangeException("SliceFrom start index is out of range.");
    }

    return OrderType::Known(sourceLength.SubtractPrefix(startIndex));
}

template <typename T>
class ArrayNode : public LazyNode<T> // если LazySequence создаётся из готового массива
{
private:
    std::shared_ptr<DynamicArray<T>> values;

public:
    explicit ArrayNode(std::shared_ptr<DynamicArray<T>> sourceValues)
        : values(sourceValues)
    {
        if (!values)
        {
            throw InvalidOperationException("ArrayNode requires values.");
        }
    }

    T Get(const Ordinal& index) const override
    {
        return (*values)[index.GetOffset()];
    }

    OrderType GetOrderType() const override
    {
        return OrderType::Finite(values->GetSize());
    }

    std::shared_ptr<LazyNode<T>> Clone() const override
    {
        return std::make_shared<ArrayNode<T>>(std::make_shared<DynamicArray<T>>(*values));
    }

    std::size_t GetMaterializedCount() const override
    {
        return values->GetSize();
    }
};

template <typename T>
class GeneratedNode : public LazyNode<T>
{
private:
    std::shared_ptr<Generator<T>> generator;
    mutable DynamicArray<T> cache;

    void EnsureGeneratedUpTo(std::size_t index) const
    {
        while (cache.GetSize() <= index)
        {
            if (!generator->HasNext())
            {
                throw IndexOutOfRangeException("Generated sequence index is out of range.");
            }
            cache.PushBack(generator->GetNext());
        }
    }

public:
    explicit GeneratedNode(std::shared_ptr<Generator<T>> sourceGenerator)
        : generator(sourceGenerator)
    {
        if (!generator)
        {
            throw InvalidOperationException("GeneratedNode requires a generator.");
        }
    }

    T Get(const Ordinal& index) const override
    {
        if (!index.IsFinite())
        {
            throw IndexOutOfRangeException("Generated sequence contains only its first omega block.");
        }

        EnsureGeneratedUpTo(index.GetOffset());
        return cache[index.GetOffset()];
    }

    OrderType GetOrderType() const override
    {
        return generator->GetOrderType();
    }

    std::shared_ptr<LazyNode<T>> Clone() const override
    {
        std::shared_ptr<GeneratedNode<T>> copy =
            std::make_shared<GeneratedNode<T>>(generator->Clone());
        copy->cache = cache;
        return copy;
    }

    std::size_t GetMaterializedCount() const override
    {
        return cache.GetSize();
    }
};

template <typename T>
class SliceNode : public MemoizedLazyNode<T>
{
private:
    std::shared_ptr<LazyNode<T>> source;
    Ordinal startIndex;
    Ordinal count;

protected:
    T Compute(const Ordinal& index) const override // index в срезе
    {
        return GetLazyNodeValue(source, startIndex.Add(index));
    }

public:
    SliceNode(std::shared_ptr<LazyNode<T>> sourceNode, const Ordinal& sourceStartIndex, const Ordinal& sourceCount)
        : source(sourceNode), startIndex(sourceStartIndex), count(sourceCount)
    {
        if (!source)
        {
            throw InvalidOperationException("SliceNode requires a source node.");
        }

        const OrderType sourceOrder = source->GetOrderType();
        if (sourceOrder.IsKnown())
        {
            const Ordinal endIndex = startIndex.Add(count);
            if (endIndex > sourceOrder.GetOrdinal())
            {
                throw IndexOutOfRangeException("Slice range is out of source sequence bounds.");
            }
        }
    }

    OrderType GetOrderType() const override
    {
        return OrderType::Known(count);
    }

    std::shared_ptr<LazyNode<T>> Clone() const override
    {
        std::shared_ptr<SliceNode<T>> copy =
            std::make_shared<SliceNode<T>>(source->Clone(), startIndex, count);
        this->CopyCacheTo(*copy);
        return copy;
    }
};

template <typename T>
class SliceFromNode : public MemoizedLazyNode<T>
{
private:
    std::shared_ptr<LazyNode<T>> source;
    Ordinal startIndex;
    OrderType orderType;

protected:
    T Compute(const Ordinal& index) const override
    {
        return GetLazyNodeValue(source, startIndex.Add(index));
    }

public:
    SliceFromNode(std::shared_ptr<LazyNode<T>> sourceNode, const Ordinal& sourceStartIndex)
        : source(sourceNode),
          startIndex(sourceStartIndex),
          orderType(OrderType::Unknown())
    {
        if (!source)
        {
            throw InvalidOperationException("SliceFromNode requires a source node.");
        }

        orderType = GetSliceFromOrderType(source->GetOrderType(), startIndex);
    }

    OrderType GetOrderType() const override
    {
        return orderType;
    }

    std::shared_ptr<LazyNode<T>> Clone() const override
    {
        std::shared_ptr<SliceFromNode<T>> copy =
            std::make_shared<SliceFromNode<T>>(source->Clone(), startIndex);
        this->CopyCacheTo(*copy);
        return copy;
    }
};

template <typename T>
class ConcatNode : public MemoizedLazyNode<T>
{
private:
    std::shared_ptr<LazyNode<T>> left;
    std::shared_ptr<LazyNode<T>> right;

protected:
    T Compute(const Ordinal& index) const override
    {
        const OrderType leftOrder = left->GetOrderType();
        if (leftOrder.IsUnknown())
        {
            throw InvalidOperationException("Cannot index concatenation whose left order type is unknown.");
        }

        const Ordinal leftLength = leftOrder.GetOrdinal();
        if (index < leftLength)
        {
            return GetLazyNodeValue(left, index);
        }

        return GetLazyNodeValue(right, index.SubtractPrefix(leftLength));
    }

public:
    ConcatNode(std::shared_ptr<LazyNode<T>> leftNode, std::shared_ptr<LazyNode<T>> rightNode)
        : left(leftNode), right(rightNode)
    {
        if (!left || !right)
        {
            throw InvalidOperationException("ConcatNode requires two source nodes.");
        }
    }

    OrderType GetOrderType() const override
    {
        return left->GetOrderType().Concatenate(right->GetOrderType());
    }

    std::shared_ptr<LazyNode<T>> Clone() const override
    {
        std::shared_ptr<ConcatNode<T>> copy =
            std::make_shared<ConcatNode<T>>(left->Clone(), right->Clone());
        this->CopyCacheTo(*copy);
        return copy;
    }
};

template <typename Source, typename Result>
class MapNode : public MemoizedLazyNode<Result>
{
private:
    std::shared_ptr<LazyNode<Source>> source;
    std::function<Result(const Source&)> mapper;

protected:
    Result Compute(const Ordinal& index) const override
    {
        return mapper(GetLazyNodeValue(source, index));
    }

public:
    MapNode(std::shared_ptr<LazyNode<Source>> sourceNode, std::function<Result(const Source&)> sourceMapper)
        : source(sourceNode), mapper(sourceMapper)
    {
        if (!source || !mapper)
        {
            throw InvalidOperationException("MapNode requires source and mapper.");
        }
    }

    OrderType GetOrderType() const override
    {
        return source->GetOrderType();
    }

    std::shared_ptr<LazyNode<Result>> Clone() const override
    {
        std::shared_ptr<MapNode<Source, Result>> copy =
            std::make_shared<MapNode<Source, Result>>(source->Clone(), mapper);
        this->CopyCacheTo(*copy);
        return copy;
    }
};

template <typename T>
class WhereNode : public LazyNode<T>
{
private:
    std::shared_ptr<LazyNode<T>> source;
    std::function<bool(const T&)> predicate;
    mutable DynamicArray<T> cache;
    mutable std::size_t nextSourceIndex = 0;

    void EnsureMatchesUpTo(std::size_t index) const
    {
        while (cache.GetSize() <= index)
        {
            const T value = GetLazyNodeValue(source, Ordinal::FromFinite(nextSourceIndex));
            ++nextSourceIndex;

            if (predicate(value))
            {
                cache.PushBack(value);
            }
        }
    }

public:
    WhereNode(std::shared_ptr<LazyNode<T>> sourceNode, std::function<bool(const T&)> sourcePredicate)
        : source(sourceNode), predicate(sourcePredicate)
    {
        if (!source || !predicate)
        {
            throw InvalidOperationException("WhereNode requires source and predicate.");
        }
    }

    T Get(const Ordinal& index) const override
    {
        if (!index.IsFinite())
        {
            throw IndexOutOfRangeException("Where sequence has unknown transfinite positions.");
        }

        EnsureMatchesUpTo(index.GetOffset());
        return cache[index.GetOffset()];
    }

    OrderType GetOrderType() const override
    {
        return OrderType::Unknown();
    }

    std::shared_ptr<LazyNode<T>> Clone() const override
    {
        std::shared_ptr<WhereNode<T>> copy =
            std::make_shared<WhereNode<T>>(source->Clone(), predicate);
        copy->cache = cache;
        copy->nextSourceIndex = nextSourceIndex;
        return copy;
    }

    std::size_t GetMaterializedCount() const override
    {
        return cache.GetSize();
    }
};

template <typename T, typename U>
class ZipNode : public MemoizedLazyNode<std::pair<T, U>>
{
private:
    std::shared_ptr<LazyNode<T>> left;
    std::shared_ptr<LazyNode<U>> right;

protected:
    std::pair<T, U> Compute(const Ordinal& index) const override
    {
        return std::pair<T, U>{
            GetLazyNodeValue(left, index),
            GetLazyNodeValue(right, index)};
    }

public:
    ZipNode(std::shared_ptr<LazyNode<T>> leftNode, std::shared_ptr<LazyNode<U>> rightNode)
        : left(leftNode), right(rightNode)
    {
        if (!left || !right)
        {
            throw InvalidOperationException("ZipNode requires two source nodes.");
        }
    }

    OrderType GetOrderType() const override
    {
        return left->GetOrderType();
    }

    std::shared_ptr<LazyNode<std::pair<T, U>>> Clone() const override
    {
        std::shared_ptr<ZipNode<T, U>> copy =
            std::make_shared<ZipNode<T, U>>(left->Clone(), right->Clone());
        this->CopyCacheTo(*copy);
        return copy;
    }
};

#endif
