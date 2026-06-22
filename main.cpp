#include <iostream>
#include <string>
#include <limits>
#include "fibonaccigenerator.hpp"
#include "lazysequence.hpp"
#include "exceptions.hpp"

void printFibonacci(LazySequence<int>& seq, int count) {
    std::cout << "First " << count << " Fibonacci numbers:\n";
    for (int i = 0; i < count; ++i) {
        try {
            std::cout << seq.Get(i) << " ";
        } catch (const IndexOutOfRange& e) {
            std::cout << "[error: " << e.what() << "] ";
        }
    }
    std::cout << std::endl;
}

void testAppend() {
    FibonacciGenerator<int> fib(30);
    LazySequence<int> seq(&fib);
    Sequence<int>* appendSeq = seq.Append(100);

    std::cout << "\nAppend test: added 100\n";
    std::cout << "Getting index 3 (Fibonacci): " << appendSeq->Get(3) << std::endl;
    std::cout << "Getting index 8 (Fibonacci): " << appendSeq->Get(8) << std::endl;

    Ordinal ord1(1, 1); // ω+1
    try {
        std::cout << "Getting index ω+1 (should be 100): " << appendSeq->Get(ord1) << std::endl;
    } catch (const IndexOutOfRange& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }
    delete appendSeq;
}

void testConcat() {
    FibonacciGenerator<int> fib1(30);
    FibonacciGenerator<int> fib2(30);
    LazySequence<int> seq1(&fib1);
    LazySequence<int> seq2(&fib2);
    Sequence<int>* concatSeq = seq1.Concat(&seq2);

    std::cout << "\nConcat test:\n";
    std::cout << "First 12 elements:\n";
    for (int i = 0; i < 12; ++i) {
        try {
            std::cout << concatSeq->Get(i) << " ";
        } catch (const IndexOutOfRange& e) {
            std::cout << "[error] ";
        }
    }
    std::cout << std::endl;

    Ordinal omega(1, 0);
    try {
        std::cout << "Element at ω (should be first of second): " << concatSeq->Get(omega) << std::endl;
    } catch (const IndexOutOfRange& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }
    delete concatSeq;
}

void testOrdinal() {
    std::cout << "\nOrdinal tests:\n";
    Ordinal five(5);
    Ordinal omega = Ordinal::Infinity();

    std::cout << "five: " << five << std::endl;
    std::cout << "omega: " << omega << std::endl;
    std::cout << "five + omega: " << (five + omega) << std::endl;
    std::cout << "omega + five: " << (omega + five) << std::endl;
    std::cout << "omega + omega: " << (omega + omega) << std::endl;

    if (five < omega) {
        std::cout << "five < omega" << std::endl;
    }
}

void testCache() {
    std::cout << "\nCache test with small buffer (size 4):\n";
    FibonacciGenerator<int> smallFib(4);
    LazySequence<int> smallSeq(&smallFib);

    std::cout << "Getting first 10 Fibonacci numbers:\n";
    for (int i = 0; i < 10; ++i) {
        try {
            std::cout << smallSeq.Get(i) << " ";
        } catch (const IndexOutOfRange& e) {
            std::cout << "[error] ";
        }
    }
    std::cout << std::endl;

    std::cout << "Materialized count: " << smallFib.materializedCount() << std::endl;

    try {
        std::cout << "Getting old index 2 again: " << smallSeq.Get(2) << std::endl;
    } catch (const IndexOutOfRange& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }
}

int main() {
    int choice;
    do {
        std::cout << "\n========== LAZY SEQUENCE MENU ==========\n";
        std::cout << "1. Print first N Fibonacci numbers\n";
        std::cout << "2. Test Append (add 100, access by ω+1)\n";
        std::cout << "3. Test Concat (two Fibonacci sequences)\n";
        std::cout << "4. Test Ordinal operations\n";
        std::cout << "5. Test Cache eviction (small buffer)\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 0:
                std::cout << "Exiting...\n";
                break;
            case 1: {
                int n;
                std::cout << "Enter number of Fibonacci numbers to display: ";
                std::cin >> n;
                if (std::cin.fail() || n < 0) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid number.\n";
                    break;
                }
                FibonacciGenerator<int> fib(30);
                LazySequence<int> seq(&fib);
                printFibonacci(seq, n);
                break;
            }
            case 2:
                testAppend();
                break;
            case 3:
                testConcat();
                break;
            case 4:
                testOrdinal();
                break;
            case 5:
                testCache();
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}