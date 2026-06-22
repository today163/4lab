#ifndef FIBONACCIGENERATOR_HPP
#define FIBONACCIGENERATOR_HPP

#include "generator.hpp"
#include "exceptions.hpp"
#include "circularbuffer.hpp"
#include "ordinal.hpp"

#define CACHE_SIZE 10

template <typename T>
class FibonacciGenerator : public Generator<T> {
private:
    CircularBuffer<T> cache;
    int lastIndex;
    T prev1;         
    T prev2;                  

    void nextFib() {
        T next;
        if (lastIndex == 0) {
            next = 1;
            prev1 = 1;
            prev2 = 0;
        } else if (lastIndex == 1) {
            next = 1;
            prev2 = prev1;
            prev1 = next;
        } else {
            next = prev1 + prev2;
            prev2 = prev1;
            prev1 = next;
        }
        cache.Add(next);
        ++lastIndex;
    }

    void ensureComputed(int n) {
        while (lastIndex <= n) {
            nextFib();
        }
    }

public:
    explicit FibonacciGenerator(int capacity = CACHE_SIZE)
        : cache(capacity), lastIndex(0), prev1(0), prev2(0) {}

    const T& Get(int index) override {
        if (index < 0)
            throw IndexOutOfRange("FibonacciGenerator::get: negative index");

        ensureComputed(index);

        return cache.Get(index);
    }

    const T& Get(const Ordinal& index) override {
        if (index.GetOmegaPart() < 0) {
            throw IndexOutOfRange("FibonacciGenerator::Get: negative ordinal index");
        } else if (index.GetOmegaPart() == 0) {
            return Get(index.GetFinitePart());
        } else {
            throw IndexOutOfRange("FibonacciGenerator::Get: index out of range");
        }
    }

    int materializedCount() const override {
        return lastIndex;
    }
};

#endif