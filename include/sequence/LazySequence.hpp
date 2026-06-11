#ifndef LAZYSEQUENCE_HPP
#define LAZYSEQUENCE_HPP

#include <cstddef>
#include <functional>
#include <memory>
#include <utility>

#include "core/DynamicArray.hpp"
#include "core/Exceptions.hpp"
#include "core/Ordinal.hpp"
#include "core/OrderType.hpp"
#include "generator/Generator.hpp"
#include "sequence/LazySequenceNodes.hpp"
#include "sequence/Sequence.hpp"


template <typename T>
class LazySequence : public Sequence<T>
{
private:
    template <typename U>
    friend class LazySequence; // для Map и Zip, где одна LazySequence<T> должна залезть в приватную часть другой LazySequence<U>

    std::shared_ptr<LazyNode<T>> root;

    explicit LazySequence(std::shared_ptr<LazyNode<T>> sourceRoot);

    void EnsureRootIsValid() const;
    void EnsureIndexInOrder(const Ordinal& index) const;
    std::shared_ptr<LazyNode<T>> CloneRoot() const;

    static std::shared_ptr<LazySequence<T>> FromRoot(std::shared_ptr<LazyNode<T>> sourceRoot); // использует конструктор для создания LazySequence из LazyNode. static нужен чтобы можно было создать LazySequence<U>, когда объекта LazySequence<U> ещё не существует. Например в Map

public:
    LazySequence();
    explicit LazySequence(const DynamicArray<T>& items);
    LazySequence(const T* items, std::size_t count);
    explicit LazySequence(std::shared_ptr<Generator<T>> generator);

    T GetFirst() const override;
    T GetLast() const override;
    T Get(std::size_t index) const override;
    T Get(const Ordinal& index) const;
    std::size_t GetCount() const override;
    std::shared_ptr<Sequence<T>> Clone() const override;

    OrderType GetOrderType() const;
    std::size_t GetMaterializedCount() const;

    std::shared_ptr<LazySequence<T>> GetSubsequence(std::size_t startIndex, std::size_t endIndex) const;
    std::shared_ptr<LazySequence<T>> Slice(std::size_t startIndex, std::size_t count) const;

    std::shared_ptr<LazySequence<T>> Append(const T& item) const;
    std::shared_ptr<LazySequence<T>> Prepend(const T& item) const;
    std::shared_ptr<LazySequence<T>> InsertAt(const T& item, std::size_t index) const;
    std::shared_ptr<LazySequence<T>> InsertAt(const T& item, const Ordinal& index) const;
    std::shared_ptr<LazySequence<T>> Concat(const std::shared_ptr<LazySequence<T>>& other) const;

    template <typename U>
    std::shared_ptr<LazySequence<U>> Map(std::function<U(const T&)> mapper) const;

    std::shared_ptr<LazySequence<T>> Where(std::function<bool(const T&)> predicate) const;

    template <typename U>
    std::shared_ptr<LazySequence<std::pair<T, U>>> Zip(const std::shared_ptr<LazySequence<U>>& other) const;
};

#include "sequence/LazySequence.tpp"

#endif
