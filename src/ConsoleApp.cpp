#include "ConsoleApp.hpp"

#include <cstdlib>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#include "core/DynamicArray.hpp"
#include "generator/ArithmeticGenerator.hpp"
#include "generator/FibonacciGenerator.hpp"
#include "generator/NaturalsGenerator.hpp"
#include "sequence/ArraySequence.hpp"
#include "sequence/LazySequence.hpp"
#include "sequence/SequenceAlgorithms.hpp"
#include "stream/SequenceReadOnlyStream.hpp"
#include "tasks/OnlineStatistics.hpp"


int ReadInt(const std::string& prompt)
{
    while (true)
    {
        std::cout << prompt;

        std::string input;
        if (!std::getline(std::cin, input))
        {
            throw InvalidOperationException("Input stream is closed.");
        }

        std::istringstream parser(input);
        int value = 0;
        if (parser >> value)
        {
            parser >> std::ws;
            if (parser.eof())
            {
                return value;
            }
        }

        std::cout << "Invalid integer. Please try again.\n";
    }
}

std::size_t ReadSize(const std::string& prompt)
{
    while (true)
    {
        std::cout << prompt;

        std::string input;
        if (!std::getline(std::cin, input))
        {
            throw InvalidOperationException("Input stream is closed.");
        }

        std::istringstream parser(input);
        long long value = 0;
        if (parser >> value)
        {
            parser >> std::ws;
            if (parser.eof() && value >= 0)
            {
                return static_cast<std::size_t>(value);
            }
        }

        std::cout << "Invalid non-negative integer. Please try again.\n";
    }
}

void PrintMenu()
{
    std::cout
        << "\n1. Create finite LazySequence<int>\n"
        << "2. Create infinite naturals LazySequence\n"
        << "3. Create Fibonacci LazySequence\n"
        << "4. Get by finite index\n"
        << "5. Get by ordinal index\n"
        << "6. Show OrderType\n"
        << "7. Show materialized count\n"
        << "8. Append value\n"
        << "9. Prepend value\n"
        << "10. Concat with demo sequence\n"
        << "11. Map square\n"
        << "12. Where even\n"
        << "13. Create stream from current sequence with read limit\n"
        << "14. Read next stream element\n"
        << "15. Run OnlineStatistics demo\n"
        << "16. Run tests\n"
        << "17. ReduceFirst demo\n"
        << "18. InsertAt by finite index\n"
        << "19. Sequence polymorphism demo\n"
        << "0. Exit\n";
}

bool HasCurrent(const std::shared_ptr<LazySequence<int>>& current)
{
    if (!current)
    {
        std::cout << "No current sequence.\n";
        return false;
    }
    return true;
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

std::shared_ptr<LazySequence<int>> CreateFiniteSequence()
{
    const std::size_t count = ReadSize("Count: ");
    DynamicArray<int> items;
    items.Reserve(count);
    for (std::size_t index = 0; index < count; ++index)
    {
        items.PushBack(ReadInt("Item " + std::to_string(index) + ": "));
    }
    return std::make_shared<LazySequence<int>>(items);
}

std::shared_ptr<LazySequence<int>> CreateDemoConcatSequence()
{
    std::cout << "1. Finite [100, 200]\n"
              << "2. Infinite arithmetic [100, 101, 102, ...]\n";
    const int choice = ReadInt("Demo sequence: ");
    if (choice == 2)
    {
        return std::make_shared<LazySequence<int>>(std::make_shared<ArithmeticGenerator<int>>(100, 1));
    }
    const int items[] = {100, 200};
    return std::make_shared<LazySequence<int>>(items, 2);
}

void RunStatisticsDemo()
{
    const double rawValues[] = {10.0, 20.0, 30.0, 40.0};
    const auto values = std::make_shared<LazySequence<double>>(rawValues, 4);
    SequenceReadOnlyStream<double> stream(values);
    OnlineStatistics statistics;
    statistics.ProcessStream(stream);
    std::cout << statistics.ToString() << '\n';
}

void RunPolymorphismDemo()
{
    const int arrayItems[] = {1, 2, 3};
    const int lazyItems[] = {10, 20, 30};
    const std::shared_ptr<Sequence<int>> arraySequence =
        std::make_shared<ArraySequence<int>>(arrayItems, 3);
    const std::shared_ptr<Sequence<int>> lazySequence =
        std::make_shared<LazySequence<int>>(lazyItems, 3);

    const int arraySum = Reduce<int>(*arraySequence, 0, SumInts);
    const int lazySum = Reduce<int>(*lazySequence, 0, SumInts);

    std::cout << "ArraySequence as Sequence<int>: first = "
              << arraySequence->GetFirst()
              << ", count = " << arraySequence->GetCount()
              << ", sum = " << arraySum << '\n';
    std::cout << "LazySequence as Sequence<int>: first = "
              << lazySequence->GetFirst()
              << ", count = " << lazySequence->GetCount()
              << ", sum = " << lazySum << '\n';
}

void RunConsoleApp()
{
    std::shared_ptr<LazySequence<int>> current;
    std::shared_ptr<SequenceReadOnlyStream<int>> currentStream;

    while (true)
    {
        PrintMenu();

        try
        {
            const int choice = ReadInt("Choice: ");
            switch (choice)
            {
                case 1:
                    current = CreateFiniteSequence();
                    currentStream.reset();
                    std::cout << "Created finite sequence.\n";
                    break;

                case 2:
                    current = std::make_shared<LazySequence<int>>(std::make_shared<NaturalsGenerator>());
                    currentStream.reset();
                    std::cout << "Created naturals sequence.\n";
                    break;

                case 3:
                    current = std::make_shared<LazySequence<int>>(std::make_shared<FibonacciGenerator>());
                    currentStream.reset();
                    std::cout << "Created Fibonacci sequence.\n";
                    break;

                case 4:
                    if (HasCurrent(current))
                    {
                        const std::size_t index = ReadSize("Index: ");
                        std::cout << current->Get(index) << '\n';
                    }
                    break;

                case 5:
                    if (HasCurrent(current))
                    {
                        const std::size_t block = ReadSize("Block: ");
                        const std::size_t offset = ReadSize("Offset: ");
                        std::cout << current->Get(Ordinal(block, offset)) << '\n';
                    }
                    break;

                case 6:
                    if (HasCurrent(current))
                    {
                        std::cout << current->GetOrderType().ToString() << '\n';
                    }
                    break;

                case 7:
                    if (HasCurrent(current))
                    {
                        std::cout << current->GetMaterializedCount() << '\n';
                    }
                    break;

                case 8:
                    if (HasCurrent(current))
                    {
                        current = current->Append(ReadInt("Value: "));
                        currentStream.reset();
                        std::cout << "Appended.\n";
                    }
                    break;

                case 9:
                    if (HasCurrent(current))
                    {
                        current = current->Prepend(ReadInt("Value: "));
                        currentStream.reset();
                        std::cout << "Prepended.\n";
                    }
                    break;

                case 10:
                    if (HasCurrent(current))
                    {
                        current = current->Concat(CreateDemoConcatSequence());
                        currentStream.reset();
                        std::cout << "Concatenated.\n";
                    }
                    break;

                case 11:
                    if (HasCurrent(current))
                    {
                        current = current->Map<int>(SquareInt);
                        currentStream.reset();
                        std::cout << "Mapped.\n";
                    }
                    break;

                case 12:
                    if (HasCurrent(current))
                    {
                        current = current->Where(IsEvenInt);
                        currentStream.reset();
                        std::cout << "Filtered.\n";
                    }
                    break;

                case 13:
                    if (HasCurrent(current))
                    {
                        const std::size_t limit = ReadSize("Read limit: ");
                        currentStream = std::make_shared<SequenceReadOnlyStream<int>>(current->Clone(), limit);
                        currentStream->Open();
                        std::cout << "Stream opened.\n";
                    }
                    break;

                case 14:
                    if (!currentStream)
                    {
                        std::cout << "No current stream.\n";
                    } else if (currentStream->IsEndOfStream())
                    {
                        std::cout << "End of stream.\n";
                    }
                    else
                    {
                        std::cout << currentStream->Read() << '\n';
                    }
                    break;

                case 15:
                    RunStatisticsDemo();
                    break;

                case 16:
                    std::system("make test");
                    break;

                case 17:
                    if (HasCurrent(current))
                    {
                        const std::size_t count = ReadSize("Count: ");
                        const int result = ReduceFirst<int>(*current, count, 0, SumInts);
                        std::cout << result << '\n';
                    }
                    break;

                case 18:
                    if (HasCurrent(current))
                    {
                        const int value = ReadInt("Value: ");
                        const std::size_t index = ReadSize("Finite index: ");
                        current = current->InsertAt(value, index);
                        currentStream.reset();
                        std::cout << "Inserted.\n";
                    }
                    break;

                case 19:
                    RunPolymorphismDemo();
                    break;

                case 0:
                    return;

                default:
                    std::cout << "Unknown menu item.\n";
                    break;
            }
        }
        catch (const std::exception& exception)
        {
            if (std::cin.eof())
            {
                return;
            }
            std::cout << "Error: " << exception.what() << '\n';
        }
    }
}
