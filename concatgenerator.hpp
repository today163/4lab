#ifndef CONCATGENERATOR_HPP
#define CONCATGENERATOR_HPP

#include "generator.hpp"
#include "exceptions.hpp"

template <typename T>
class ConcatGenerator : public Generator<T> {
private:
    Generator<T>* first;
    Generator<T>* second;

public:
    ConcatGenerator(Generator<T>* firstGen, Generator<T>* secondGen)
        : first(firstGen), second(secondGen) {}

    const T& Get(int index) override {
        if (index < 0)
            throw IndexOutOfRange("ConcatGenerator::Get: negative index");

        return first->Get(index);
    }

    const T& Get(const Ordinal& index) override {
        if (index.GetOmegaPart() < 0) {
            throw IndexOutOfRange("ConcatGenerator::Get: negative ordinal index");
        }

        if (index.GetOmegaPart() == 0) {
            return first->Get(index.GetFinitePart());
        } 
        else if (index.GetOmegaPart() == 1) {
            return second->Get(index.GetFinitePart());
        } 
        else {
            throw IndexOutOfRange("ConcatGenerator::Get: index out of range");
        }
    }

    int materializedCount() const override {
        return first->materializedCount() + second->materializedCount();
    }
};

#endif