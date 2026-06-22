#ifndef LAZYSEQUENCE_HPP
#define LAZYSEQUENCE_HPP

#include "sequence.hpp"
#include "generator.hpp"
#include "appendgenerator.hpp"
#include "concatgenerator.hpp"
#include "exceptions.hpp"

template <typename T>
class LazySequence : public Sequence<T> {
private:
    Generator<T>* generator;

public:
    LazySequence(Generator<T>* g) : generator(g) {}

    const T& Get(int index) const override {
        return generator->Get(index);
    }

    const T& Get(const Ordinal& index) const override {
        return generator->Get(index);
    }

    Ordinal GetLength() const override {
        return Ordinal::Infinity();
    }

    Sequence<T>* Append(const T& item) const override {

        AppendGenerator<T>* appendGen =
            new AppendGenerator<T>(generator, item);

        return new LazySequence<T>(appendGen);
    }

    Sequence<T>* Concat(Sequence<T>* sequence) override {
        LazySequence<T>* other = dynamic_cast<LazySequence<T>*>(sequence);
        if (other == nullptr) {
            throw std::invalid_argument("LazySequence::Concat: sequence is not LazySequence");
        }
        return new LazySequence<T>(
            new ConcatGenerator<T>(generator, other->generator)
        );
    }

    Sequence<T>* Clone() const override {
        return new LazySequence<T>(generator);
    }

    Sequence<T>* CreateEmpty() const override {
        return nullptr;
    }
};

#endif