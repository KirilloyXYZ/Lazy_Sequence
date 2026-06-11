#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "core/DynamicArray.hpp"
#include "core/Exceptions.hpp"
#include "core/Optional.hpp"
#include "core/Ordinal.hpp"
#include "core/OrderType.hpp"
#include "generator/ArithmeticGenerator.hpp"
#include "generator/FibonacciGenerator.hpp"
#include "generator/Generator.hpp"
#include "generator/NaturalsGenerator.hpp"
#include "sequence/ArraySequence.hpp"
#include "sequence/LazySequence.hpp"
#include "sequence/Sequence.hpp"
#include "sequence/SequenceAlgorithms.hpp"
#include "stream/SequenceReadOnlyStream.hpp"
#include "stream/SequenceWriteOnlyStream.hpp"
#include "tasks/OnlineStatistics.hpp"

class TestRunner
{
private:
    int passedCount = 0;
    int failedCount = 0;

public:
    void Run(const std::string& name, void (*test)())
    {
        try
        {
            test();
            ++passedCount;
            std::cout << "[PASS] " << name << '\n';
        }
        catch (const std::exception& exception)
        {
            ++failedCount;
            std::cout << "[FAIL] " << name << ": " << exception.what() << '\n';
        }
    }

    int Result() const
    {
        std::cout << "\nPassed: " << passedCount << ", failed: " << failedCount << '\n';
        return failedCount == 0 ? 0 : 1;
    }
};

void Require(bool condition, const std::string& message)
{
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}

template <typename T>
void RequireEqual(const T& actual, const T& expected, const std::string& message)
{
    if (!(actual == expected))
    {
        throw std::runtime_error(message);
    }
}

void RequireClose(double actual, double expected, const std::string& message)
{
    if (std::abs(actual - expected) > 1e-9)
    {
        throw std::runtime_error(message);
    }
}

int SumInts(int accumulator, int value)
{
    return accumulator + value;
}

int SquareInt(const int& value)
{
    return value * value;
}

bool IsEvenInt(const int& value)
{
    return value % 2 == 0;
}

class CountingFiniteGenerator : public Generator<int>
{
private:
    int* callCount;
    std::size_t count;
    std::size_t currentIndex;
    int firstValue;
    int step;

public:
    CountingFiniteGenerator(int& sourceCallCount, std::size_t sourceCount, int sourceFirstValue, int sourceStep)
        : callCount(&sourceCallCount),
          count(sourceCount),
          currentIndex(0),
          firstValue(sourceFirstValue),
          step(sourceStep)
    {
    }

    int GetNext() override
    {
        if (!HasNext())
        {
            throw IndexOutOfRangeException("CountingFiniteGenerator reached the end.");
        }

        ++(*callCount);
        const int value = firstValue + static_cast<int>(currentIndex) * step;
        ++currentIndex;
        return value;
    }

    bool HasNext() const override
    {
        return currentIndex < count;
    }

    OrderType GetOrderType() const override
    {
        return OrderType::Finite(count);
    }

    std::shared_ptr<Generator<int>> Clone() const override
    {
        return std::make_shared<CountingFiniteGenerator>(*this);
    }
};

class CountingTimesTenMapper
{
private:
    int* callCount;

public:
    explicit CountingTimesTenMapper(int& sourceCallCount)
        : callCount(&sourceCallCount)
    {
    }

    int operator()(const int& value) const
    {
        ++(*callCount);
        return value * 10;
    }
};

void TestCoreTypes()
{
    const Optional<int> none = Optional<int>::None();
    const Optional<int> some = Optional<int>::Some(42);
    Require(!none.HasValue(), "Optional None must not contain a value.");
    Require(some.HasValue() && some.Value() == 42, "Optional Some value mismatch.");

    RequireEqual(Ordinal::FromFinite(5).Add(Ordinal(1, 0)), Ordinal(1, 0), "Finite plus omega mismatch.");
    RequireEqual(Ordinal(1, 0).Add(Ordinal::FromFinite(3)), Ordinal(1, 3), "Omega plus finite mismatch.");
    RequireEqual(Ordinal(1, 0).Add(Ordinal(1, 0)), Ordinal(2, 0), "Omega plus omega mismatch.");
    RequireEqual(Ordinal(2, 5).SubtractPrefix(Ordinal(1, 0)), Ordinal(1, 5), "Ordinal prefix subtraction mismatch.");
    Require(!Ordinal(1, 0).Predecessor().HasValue(), "Omega must not have a predecessor.");
    RequireEqual(Ordinal(1, 2).Predecessor().Value(), Ordinal(1, 1), "Ordinal predecessor mismatch.");

    const OrderType omegaPlusOne = OrderType::Omega().Concatenate(OrderType::Finite(1));
    RequireEqual(omegaPlusOne, OrderType::OmegaPlusFinite(1), "OrderType concatenation mismatch.");
    Require(omegaPlusOne.HasLast(), "Omega plus one must have a last element.");
    RequireEqual(omegaPlusOne.GetLastOrdinal(), Ordinal(1, 0), "Last ordinal mismatch.");
    RequireEqual(OrderType::Omega().Concatenate(OrderType::Omega()), OrderType::OmegaTimes(2), "Omega concat mismatch.");
}

void TestDynamicArrayAndPolymorphism()
{
    DynamicArray<int> values;
    values.PushBack(1);
    values.PushBack(2);
    values.PushBack(3);
    RequireEqual(values.GetSize(), static_cast<std::size_t>(3), "DynamicArray size mismatch.");
    RequireEqual(values.Get(1), 2, "DynamicArray value mismatch.");

    DynamicArray<int> copy(values);
    copy[1] = 99;
    RequireEqual(values.Get(1), 2, "DynamicArray copy must be independent.");

    const int arrayItems[] = {1, 2, 3};
    const int lazyItems[] = {10, 20, 30};
    const std::shared_ptr<Sequence<int>> arraySequence = std::make_shared<ArraySequence<int>>(arrayItems, 3);
    const std::shared_ptr<Sequence<int>> lazySequence = std::make_shared<LazySequence<int>>(lazyItems, 3);

    RequireEqual(arraySequence->GetFirst(), 1, "Polymorphic ArraySequence mismatch.");
    RequireEqual(lazySequence->GetLast(), 30, "Polymorphic LazySequence mismatch.");
    RequireEqual(Reduce<int>(*arraySequence, 0, SumInts), 6, "ArraySequence Reduce mismatch.");
    RequireEqual(Reduce<int>(*lazySequence, 0, SumInts), 60, "LazySequence Reduce mismatch.");
    RequireEqual(arraySequence->Clone()->Get(1), 2, "Polymorphic Clone mismatch.");
}

void TestFiniteLazySequence()
{
    const int items[] = {1, 2, 3, 4};
    const LazySequence<int> sequence(items, 4);

    RequireEqual(sequence.GetCount(), static_cast<std::size_t>(4), "Finite count mismatch.");
    RequireEqual(sequence.GetFirst(), 1, "GetFirst mismatch.");
    RequireEqual(sequence.GetLast(), 4, "GetLast mismatch.");
    RequireEqual(sequence.Get(Ordinal::FromFinite(2)), 3, "Ordinal Get mismatch.");
    RequireEqual(sequence.GetOrderType(), OrderType::Finite(4), "Finite order type mismatch.");

    const std::shared_ptr<LazySequence<int>> slice = sequence.GetSubsequence(1, 2);
    RequireEqual(slice->GetCount(), static_cast<std::size_t>(2), "Slice count mismatch.");
    RequireEqual(slice->Get(0), 2, "Slice first value mismatch.");
    RequireEqual(slice->Get(1), 3, "Slice second value mismatch.");

    const std::shared_ptr<LazySequence<int>> inserted = sequence.InsertAt(99, 2);
    RequireEqual(inserted->GetCount(), static_cast<std::size_t>(5), "InsertAt count mismatch.");
    RequireEqual(inserted->Get(2), 99, "InsertAt value mismatch.");
    RequireEqual(inserted->Get(3), 3, "InsertAt shifted value mismatch.");
}

void TestGeneratedLazySequence()
{
    LazySequence<int> naturals(std::make_shared<NaturalsGenerator>());
    RequireEqual(naturals.GetOrderType(), OrderType::Omega(), "Naturals order type mismatch.");
    RequireEqual(naturals.Get(100), 100, "Naturals Get mismatch.");
    RequireEqual(naturals.GetMaterializedCount(), static_cast<std::size_t>(101), "Naturals cache size mismatch.");
    RequireEqual(naturals.Get(100), 100, "Repeated Naturals Get mismatch.");
    RequireEqual(naturals.GetMaterializedCount(), static_cast<std::size_t>(101), "Repeated Get must not grow cache.");

    LazySequence<int> fibonacci(std::make_shared<FibonacciGenerator>());
    RequireEqual(fibonacci.Get(6), 8, "Fibonacci Get mismatch.");

    LazySequence<int> arithmetic(std::make_shared<ArithmeticGenerator<int>>(3, 4));
    RequireEqual(arithmetic.Get(3), 15, "Arithmetic generator mismatch.");
}

void TestInfiniteOperations()
{
    LazySequence<int> naturals(std::make_shared<NaturalsGenerator>());

    const std::shared_ptr<LazySequence<int>> appended = naturals.Append(999);
    RequireEqual(appended->GetOrderType(), OrderType::OmegaPlusFinite(1), "Infinite Append order mismatch.");
    RequireEqual(appended->Get(Ordinal(1, 0)), 999, "Infinite Append value mismatch.");
    RequireEqual(appended->GetLast(), 999, "Infinite Append last value mismatch.");

    const std::shared_ptr<LazySequence<int>> prepended = naturals.Prepend(100);
    RequireEqual(prepended->Get(0), 100, "Infinite Prepend first value mismatch.");
    RequireEqual(prepended->Get(1), 0, "Infinite Prepend shifted value mismatch.");
    RequireEqual(prepended->GetOrderType(), OrderType::Omega(), "Infinite Prepend order mismatch.");

    const std::shared_ptr<LazySequence<int>> second =
        std::make_shared<LazySequence<int>>(std::make_shared<ArithmeticGenerator<int>>(100, 1));
    const std::shared_ptr<LazySequence<int>> concatenated = naturals.Concat(second);
    RequireEqual(concatenated->GetOrderType(), OrderType::OmegaTimes(2), "Infinite Concat order mismatch.");
    RequireEqual(concatenated->Get(Ordinal(1, 10)), 110, "Infinite Concat second block mismatch.");

    const std::shared_ptr<LazySequence<int>> insertedFinite = naturals.InsertAt(50, 2);
    RequireEqual(insertedFinite->Get(2), 50, "Finite-index InsertAt value mismatch.");
    RequireEqual(insertedFinite->Get(3), 2, "Finite-index InsertAt shift mismatch.");

    const std::shared_ptr<LazySequence<int>> insertedAtOmega = appended->InsertAt(100, Ordinal(1, 0));
    RequireEqual(insertedAtOmega->GetOrderType(), OrderType::OmegaPlusFinite(2), "Ordinal InsertAt order mismatch.");
    RequireEqual(insertedAtOmega->Get(Ordinal(1, 0)), 100, "Ordinal InsertAt value mismatch.");
    RequireEqual(insertedAtOmega->Get(Ordinal(1, 1)), 999, "Ordinal InsertAt tail mismatch.");
}

void TestMapWhereZip()
{
    LazySequence<int> naturals(std::make_shared<NaturalsGenerator>());
    const std::shared_ptr<LazySequence<int>> squares = naturals.Map<int>(SquareInt);
    RequireEqual(squares->Get(5), 25, "Map result mismatch.");
    RequireEqual(squares->GetOrderType(), OrderType::Omega(), "Map must preserve order type.");

    const std::shared_ptr<LazySequence<int>> evens = naturals.Where(IsEvenInt);
    RequireEqual(evens->Get(5), 10, "Where result mismatch.");
    RequireEqual(evens->GetOrderType(), OrderType::Unknown(), "Where order type must be unknown.");

    const int leftItems[] = {1, 2};
    const int rightItems[] = {10, 20};
    const LazySequence<int> left(leftItems, 2);
    const std::shared_ptr<LazySequence<int>> right = std::make_shared<LazySequence<int>>(rightItems, 2);
    const std::shared_ptr<LazySequence<std::pair<int, int>>> zipped = left.Zip<int>(right);
    RequireEqual(zipped->Get(1), std::make_pair(2, 20), "Zip result mismatch.");
}

void TestLaziness()
{
    int mapSourceCalls = 0;
    int mapperCalls = 0;
    LazySequence<int> mapSource(std::make_shared<CountingFiniteGenerator>(mapSourceCalls, 4, 1, 1));
    const std::shared_ptr<LazySequence<int>> mapped = mapSource.Map<int>(CountingTimesTenMapper(mapperCalls));

    RequireEqual(mapSourceCalls, 0, "Map creation must not read the source.");
    RequireEqual(mapperCalls, 0, "Map creation must not call the mapper.");
    RequireEqual(mapped->Get(2), 30, "Lazy Map result mismatch.");
    RequireEqual(mapSourceCalls, 3, "Map must read only up to the requested generated element.");
    RequireEqual(mapperCalls, 1, "Map must call mapper once for one requested index.");
    RequireEqual(mapped->Get(2), 30, "Repeated Map result mismatch.");
    RequireEqual(mapperCalls, 1, "Repeated Map Get must use cache.");

    int whereSourceCalls = 0;
    LazySequence<int> whereSource(std::make_shared<CountingFiniteGenerator>(whereSourceCalls, 6, 1, 1));
    const std::shared_ptr<LazySequence<int>> filtered = whereSource.Where(IsEvenInt);
    RequireEqual(whereSourceCalls, 0, "Where creation must not read the source.");
    RequireEqual(filtered->Get(0), 2, "Lazy Where result mismatch.");
    RequireEqual(whereSourceCalls, 2, "Where must stop at the first matching value.");

    int leftCalls = 0;
    int rightCalls = 0;
    const LazySequence<int> left(std::make_shared<CountingFiniteGenerator>(leftCalls, 2, 1, 1));
    const std::shared_ptr<LazySequence<int>> right =
        std::make_shared<LazySequence<int>>(std::make_shared<CountingFiniteGenerator>(rightCalls, 2, 10, 1));
    const std::shared_ptr<LazySequence<int>> concatenated = left.Concat(right);

    RequireEqual(leftCalls + rightCalls, 0, "Concat creation must not read either source.");
    RequireEqual(concatenated->Get(0), 1, "Lazy Concat left value mismatch.");
    RequireEqual(rightCalls, 0, "Reading the left part must not touch the right part.");
    RequireEqual(concatenated->Get(2), 10, "Lazy Concat right value mismatch.");
    RequireEqual(rightCalls, 1, "Concat must read only the requested right value.");
}

void TestReduce()
{
    const int items[] = {1, 2, 3, 4};
    const LazySequence<int> finite(items, 4);
    RequireEqual(Reduce<int>(finite, 0, SumInts), 10, "Finite Reduce mismatch.");

    LazySequence<int> naturals(std::make_shared<NaturalsGenerator>());
    RequireEqual(ReduceFirst<int>(naturals, 5, 0, SumInts), 10, "Infinite ReduceFirst mismatch.");

    bool infiniteReduceRejected = false;
    try
    {
        Reduce<int>(naturals, 0, SumInts);
    }
    catch (const InvalidOperationException&)
    {
        infiniteReduceRejected = true;
    }
    Require(infiniteReduceRejected, "Full Reduce must reject an infinite sequence.");
}

void TestStreams()
{
    const int items[] = {10, 20, 30};
    const std::shared_ptr<LazySequence<int>> sequence = std::make_shared<LazySequence<int>>(items, 3);
    SequenceReadOnlyStream<int> reader(sequence);

    reader.Open();
    RequireEqual(reader.Read(), 10, "Stream first read mismatch.");
    RequireEqual(reader.GetPosition(), static_cast<std::size_t>(1), "Stream position mismatch.");
    reader.Seek(2);
    RequireEqual(reader.Read(), 30, "Stream read after Seek mismatch.");
    Require(reader.IsEndOfStream(), "Stream must reach its end.");
    reader.Close();

    SequenceWriteOnlyStream<int> writer;
    writer.Open();
    writer.Write(7);
    writer.Write(8);
    writer.Close();

    const std::shared_ptr<LazySequence<int>> written = writer.ToSequence();
    RequireEqual(written->GetCount(), static_cast<std::size_t>(2), "Written sequence count mismatch.");
    RequireEqual(written->Get(0), 7, "Written sequence first value mismatch.");
    RequireEqual(written->Get(1), 8, "Written sequence second value mismatch.");
}

void TestOnlineStatistics()
{
    const std::shared_ptr<LazySequence<double>> empty = std::make_shared<LazySequence<double>>();
    SequenceReadOnlyStream<double> emptyStream(empty);
    OnlineStatistics emptyStatistics;
    emptyStatistics.ProcessStream(emptyStream);
    RequireEqual(emptyStatistics.GetCount(), static_cast<std::size_t>(0), "Empty statistics count mismatch.");
    Require(!emptyStatistics.GetMean().HasValue(), "Empty statistics mean must be absent.");

    const double values[] = {10.0, 20.0, 30.0, 40.0};
    const std::shared_ptr<LazySequence<double>> sequence = std::make_shared<LazySequence<double>>(values, 4);
    SequenceReadOnlyStream<double> stream(sequence);
    OnlineStatistics statistics;
    statistics.ProcessStream(stream);

    RequireEqual(statistics.GetCount(), static_cast<std::size_t>(4), "Statistics count mismatch.");
    RequireClose(statistics.GetSum(), 100.0, "Statistics sum mismatch.");
    RequireClose(statistics.GetMin().Value(), 10.0, "Statistics minimum mismatch.");
    RequireClose(statistics.GetMax().Value(), 40.0, "Statistics maximum mismatch.");
    RequireClose(statistics.GetMean().Value(), 25.0, "Statistics mean mismatch.");
    RequireClose(statistics.GetVariance().Value(), 125.0, "Statistics variance mismatch.");
}

int main()
{
    TestRunner runner;

    runner.Run("CoreTypes", TestCoreTypes);
    runner.Run("DynamicArrayAndPolymorphism", TestDynamicArrayAndPolymorphism);
    runner.Run("FiniteLazySequence", TestFiniteLazySequence);
    runner.Run("GeneratedLazySequence", TestGeneratedLazySequence);
    runner.Run("InfiniteOperations", TestInfiniteOperations);
    runner.Run("MapWhereZip", TestMapWhereZip);
    runner.Run("Laziness", TestLaziness);
    runner.Run("Reduce", TestReduce);
    runner.Run("Streams", TestStreams);
    runner.Run("OnlineStatistics", TestOnlineStatistics);

    return runner.Result();
}
