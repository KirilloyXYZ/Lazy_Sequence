all: lr4_app

lr4_app: main.o ConsoleApp.o Exceptions.o Ordinal.o OrderType.o NaturalsGenerator.o FibonacciGenerator.o OnlineStatistics.o
	g++ main.o ConsoleApp.o Exceptions.o Ordinal.o OrderType.o NaturalsGenerator.o FibonacciGenerator.o OnlineStatistics.o -o lr4_app

main.o: src/main.cpp src/ConsoleApp.hpp
	g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude -Isrc -c src/main.cpp -o main.o

ConsoleApp.o: src/ConsoleApp.cpp src/ConsoleApp.hpp include/core/DynamicArray.hpp include/core/Exceptions.hpp include/core/Optional.hpp include/core/Ordinal.hpp include/core/OrderType.hpp include/generator/Generator.hpp include/generator/ArithmeticGenerator.hpp include/generator/NaturalsGenerator.hpp include/generator/FibonacciGenerator.hpp include/sequence/Sequence.hpp include/sequence/ArraySequence.hpp include/sequence/LazySequence.hpp include/sequence/LazySequence.tpp include/sequence/LazySequenceNodes.hpp include/sequence/SequenceAlgorithms.hpp include/stream/ReadOnlyStream.hpp include/stream/SequenceReadOnlyStream.hpp include/tasks/OnlineStatistics.hpp
	g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude -Isrc -c src/ConsoleApp.cpp -o ConsoleApp.o

Exceptions.o: src/core/Exceptions.cpp include/core/Exceptions.hpp
	g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude -c src/core/Exceptions.cpp -o Exceptions.o

Ordinal.o: src/core/Ordinal.cpp include/core/Ordinal.hpp include/core/Optional.hpp include/core/Exceptions.hpp
	g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude -c src/core/Ordinal.cpp -o Ordinal.o

OrderType.o: src/core/OrderType.cpp include/core/OrderType.hpp include/core/Ordinal.hpp include/core/Optional.hpp include/core/Exceptions.hpp
	g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude -c src/core/OrderType.cpp -o OrderType.o

NaturalsGenerator.o: src/generator/NaturalsGenerator.cpp include/generator/NaturalsGenerator.hpp include/generator/Generator.hpp include/core/OrderType.hpp include/core/Ordinal.hpp
	g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude -c src/generator/NaturalsGenerator.cpp -o NaturalsGenerator.o

FibonacciGenerator.o: src/generator/FibonacciGenerator.cpp include/generator/FibonacciGenerator.hpp include/generator/Generator.hpp include/core/OrderType.hpp include/core/Ordinal.hpp
	g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude -c src/generator/FibonacciGenerator.cpp -o FibonacciGenerator.o

OnlineStatistics.o: src/tasks/OnlineStatistics.cpp include/tasks/OnlineStatistics.hpp include/core/Optional.hpp include/core/Exceptions.hpp include/stream/ReadOnlyStream.hpp
	g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude -c src/tasks/OnlineStatistics.cpp -o OnlineStatistics.o

tests: tests.o Exceptions.o Ordinal.o OrderType.o NaturalsGenerator.o FibonacciGenerator.o OnlineStatistics.o
	g++ tests.o Exceptions.o Ordinal.o OrderType.o NaturalsGenerator.o FibonacciGenerator.o OnlineStatistics.o -o tests

tests.o: tests/tests.cpp include/core/DynamicArray.hpp include/core/Exceptions.hpp include/core/Optional.hpp include/core/Ordinal.hpp include/core/OrderType.hpp include/generator/Generator.hpp include/generator/ArithmeticGenerator.hpp include/generator/NaturalsGenerator.hpp include/generator/FibonacciGenerator.hpp include/sequence/Sequence.hpp include/sequence/ArraySequence.hpp include/sequence/LazySequence.hpp include/sequence/LazySequence.tpp include/sequence/LazySequenceNodes.hpp include/sequence/SequenceAlgorithms.hpp include/stream/ReadOnlyStream.hpp include/stream/WriteOnlyStream.hpp include/stream/SequenceReadOnlyStream.hpp include/stream/SequenceWriteOnlyStream.hpp include/tasks/OnlineStatistics.hpp
	g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude -Isrc -c tests/tests.cpp -o tests.o

run: lr4_app
	./lr4_app

run_tests: tests
	./tests

test: run_tests

clean:
	del /Q *.o lr4_app.exe tests.exe 2>NUL
