#ifndef LAZYSEQUENCE_TPP
#define LAZYSEQUENCE_TPP

template <typename T>
std::shared_ptr<LazyNode<T>> MakeArrayRoot(std::shared_ptr<DynamicArray<T>> values)
{
    return std::make_shared<ArrayNode<T>>(values);
}

template <typename T>
std::shared_ptr<LazyNode<T>> MakeSingletonRoot(const T& item)
{
    std::shared_ptr<DynamicArray<T>> values = std::make_shared<DynamicArray<T>>();
    values->PushBack(item);
    return MakeArrayRoot<T>(values);
}

template <typename T>
std::shared_ptr<LazyNode<T>> MakeGeneratedRoot(std::shared_ptr<Generator<T>> generator)
{
    return std::make_shared<GeneratedNode<T>>(generator);
}

template <typename T>
std::shared_ptr<LazyNode<T>> MakeSliceRoot(std::shared_ptr<LazyNode<T>> source, const Ordinal& startIndex, const Ordinal& count)
{
    return std::make_shared<SliceNode<T>>(source, startIndex, count);
}

template <typename T>
std::shared_ptr<LazyNode<T>> MakeSliceFromRoot(std::shared_ptr<LazyNode<T>> source, const Ordinal& startIndex)
{
    return std::make_shared<SliceFromNode<T>>(source, startIndex);
}

template <typename T>
std::shared_ptr<LazyNode<T>> MakeConcatRoot(std::shared_ptr<LazyNode<T>> left, std::shared_ptr<LazyNode<T>> right)
{
    return std::make_shared<ConcatNode<T>>(left, right);
}

template <typename Source, typename Result>
std::shared_ptr<LazyNode<Result>> MakeMapRoot(std::shared_ptr<LazyNode<Source>> source, std::function<Result(const Source&)> mapper)
{
    return std::make_shared<MapNode<Source, Result>>(source, mapper);
}

template <typename T>
std::shared_ptr<LazyNode<T>> MakeWhereRoot(std::shared_ptr<LazyNode<T>> source, std::function<bool(const T&)> predicate)
{
    return std::make_shared<WhereNode<T>>(source, predicate);
}

template <typename T, typename U>
std::shared_ptr<LazyNode<std::pair<T, U>>> MakeZipRoot(std::shared_ptr<LazyNode<T>> left, std::shared_ptr<LazyNode<U>> right)
{
    return std::make_shared<ZipNode<T, U>>(left, right);
}

template <typename T>
LazySequence<T>::LazySequence()
    : root(MakeArrayRoot<T>(std::make_shared<DynamicArray<T>>()))
{
}

template <typename T>
LazySequence<T>::LazySequence(const DynamicArray<T>& items)
    : root(MakeArrayRoot<T>(std::make_shared<DynamicArray<T>>(items)))
{
}

template <typename T>
LazySequence<T>::LazySequence(const T* items, std::size_t count)
{
    if (items == nullptr && count > 0)
    {
        throw InvalidOperationException("Cannot create sequence from null data pointer.");
    }

    root = MakeArrayRoot<T>(std::make_shared<DynamicArray<T>>(items, count));
}

template <typename T>
LazySequence<T>::LazySequence(std::shared_ptr<Generator<T>> generator)
    : root(MakeGeneratedRoot<T>(generator))
{
}

template <typename T>
LazySequence<T>::LazySequence(std::shared_ptr<LazyNode<T>> sourceRoot)
    : root(sourceRoot)
{
    EnsureRootIsValid();
}

template <typename T>
void LazySequence<T>::EnsureRootIsValid() const
{
    if (!root)
    {
        throw InvalidOperationException("LazySequence root node is null.");
    }
}

template <typename T>
void LazySequence<T>::EnsureIndexInOrder(const Ordinal& index) const
{
    EnsureRootIsValid();
    const OrderType orderType = root->GetOrderType();
    if (orderType.IsKnown() && index >= orderType.GetOrdinal())
    {
        throw IndexOutOfRangeException("Sequence index is out of range.");
    }
}

template <typename T>
std::shared_ptr<LazyNode<T>> LazySequence<T>::CloneRoot() const
{
    EnsureRootIsValid();
    return root->Clone();
}

template <typename T>
std::shared_ptr<LazySequence<T>> LazySequence<T>::FromRoot(std::shared_ptr<LazyNode<T>> sourceRoot)
{
    return std::shared_ptr<LazySequence<T>>(new LazySequence<T>(sourceRoot));
}

template <typename T>
T LazySequence<T>::GetFirst() const
{
    const OrderType orderType = GetOrderType();
    if (orderType.IsKnown() && orderType.GetOrdinal() == Ordinal::FromFinite(0))
    {
        throw EmptySequenceException("Cannot get first element of an empty sequence.");
    }
    return Get(0);
}

template <typename T>
T LazySequence<T>::GetLast() const
{
    const OrderType orderType = GetOrderType();
    if (orderType.IsKnown() && orderType.GetOrdinal() == Ordinal::FromFinite(0))
    {
        throw EmptySequenceException("Cannot get last element of an empty sequence.");
    }

    if (!orderType.HasLast())
    {
        throw InvalidOperationException("Sequence has no last element.");
    }

    return Get(orderType.GetLastOrdinal());
}

template <typename T>
T LazySequence<T>::Get(std::size_t index) const
{
    return Get(Ordinal::FromFinite(index));
}

template <typename T>
T LazySequence<T>::Get(const Ordinal& index) const
{
    EnsureIndexInOrder(index);
    return root->Get(index);
}

template <typename T>
std::size_t LazySequence<T>::GetCount() const
{
    const OrderType orderType = GetOrderType();
    if (orderType.IsUnknown() || !orderType.GetOrdinal().IsFinite())
    {
        throw InvalidOperationException("GetCount is available only for finite lazy sequences.");
    }
    return orderType.GetOrdinal().GetOffset();
}

template <typename T>
std::shared_ptr<Sequence<T>> LazySequence<T>::Clone() const
{
    return FromRoot(CloneRoot());
}

template <typename T>
OrderType LazySequence<T>::GetOrderType() const
{
    EnsureRootIsValid();
    return root->GetOrderType();
}

template <typename T>
std::size_t LazySequence<T>::GetMaterializedCount() const
{
    EnsureRootIsValid();
    return root->GetMaterializedCount();
}

template <typename T>
std::shared_ptr<LazySequence<T>> LazySequence<T>::GetSubsequence(std::size_t startIndex, std::size_t endIndex) const
{
    if (startIndex > endIndex)
    {
        throw InvalidOperationException("Subsequence start index cannot be greater than end index.");
    }

    return Slice(startIndex, endIndex - startIndex + 1);
}

template <typename T>
std::shared_ptr<LazySequence<T>> LazySequence<T>::Slice(std::size_t startIndex, std::size_t count) const
{
    return FromRoot(MakeSliceRoot<T>(CloneRoot(), Ordinal::FromFinite(startIndex), Ordinal::FromFinite(count)));
}

template <typename T>
std::shared_ptr<LazySequence<T>> LazySequence<T>::Append(const T& item) const
{
    return Concat(FromRoot(MakeSingletonRoot<T>(item)));
}

template <typename T>
std::shared_ptr<LazySequence<T>> LazySequence<T>::Prepend(const T& item) const
{
    return FromRoot(MakeConcatRoot<T>(MakeSingletonRoot<T>(item), CloneRoot()));
}

template <typename T>
std::shared_ptr<LazySequence<T>> LazySequence<T>::InsertAt(const T& item, std::size_t index) const
{
    return InsertAt(item, Ordinal::FromFinite(index));
}

template <typename T>
std::shared_ptr<LazySequence<T>> LazySequence<T>::InsertAt(const T& item, const Ordinal& index) const
{
    const OrderType orderType = GetOrderType();
    if (orderType.IsKnown() && index > orderType.GetOrdinal())
    {
        throw IndexOutOfRangeException("InsertAt index is out of range.");
    }

    const std::shared_ptr<LazySequence<T>> prefix =
        FromRoot(MakeSliceRoot<T>(CloneRoot(), Ordinal::FromFinite(0), index));
    const std::shared_ptr<LazySequence<T>> middle =
        FromRoot(MakeSingletonRoot<T>(item));
    const std::shared_ptr<LazySequence<T>> suffix =
        FromRoot(MakeSliceFromRoot<T>(CloneRoot(), index));

    return prefix->Concat(middle)->Concat(suffix);
}

template <typename T>
std::shared_ptr<LazySequence<T>> LazySequence<T>::Concat(const std::shared_ptr<LazySequence<T>>& other) const
{
    if (!other)
    {
        throw InvalidOperationException("Concat requires a non-null sequence.");
    }

    return FromRoot(MakeConcatRoot<T>(CloneRoot(), other->CloneRoot()));
}

template <typename T>
template <typename U>
std::shared_ptr<LazySequence<U>> LazySequence<T>::Map(std::function<U(const T&)> mapper) const
{
    if (!mapper)
    {
        throw InvalidOperationException("Map requires a valid mapper function.");
    }

    return LazySequence<U>::FromRoot(MakeMapRoot<T, U>(CloneRoot(), mapper));
}

template <typename T>
std::shared_ptr<LazySequence<T>> LazySequence<T>::Where(std::function<bool(const T&)> predicate) const
{
    if (!predicate)
    {
        throw InvalidOperationException("Where requires a valid predicate function.");
    }

    return FromRoot(MakeWhereRoot<T>(CloneRoot(), predicate));
}

template <typename T>
template <typename U>
std::shared_ptr<LazySequence<std::pair<T, U>>> LazySequence<T>::Zip(const std::shared_ptr<LazySequence<U>>& other) const
{
    if (!other)
    {
        throw InvalidOperationException("Zip requires a non-null sequence.");
    }

    const OrderType leftOrder = GetOrderType();
    const OrderType rightOrder = other->GetOrderType();
    if (leftOrder.IsUnknown() || rightOrder.IsUnknown())
    {
        throw InvalidOperationException("Zip does not support unknown order types.");
    }
    if (!(leftOrder == rightOrder))
    {
        throw InvalidOperationException("Zip requires compatible order types.");
    }

    return LazySequence<std::pair<T, U>>::FromRoot(MakeZipRoot<T, U>(CloneRoot(), other->CloneRoot()));
}

#endif
