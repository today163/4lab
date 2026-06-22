#ifndef APPENDGENERATOR_HPP
#define APPENDGENERATOR_HPP

#include "generator.hpp"
#include "exceptions.hpp"

template <typename T>
class AppendGenerator : public Generator<T> {
private:
    Generator<T>* gen;
    T appended;

public:
    AppendGenerator(Generator<T>* g, const T& app)
        : gen(g), appended(app) {}

    const T& Get(int index) override {
        return gen->Get(index);
    }

    const T& Get(const Ordinal& index) override {
        if (index.GetOmegaPart() < 0) {
            throw IndexOutOfRange("ConcatGenerator::Get: negative ordinal index");
        } else if (index.GetOmegaPart() == 0) {
            return Get(index.GetFinitePart());
        } else if (index.GetOmegaPart() == 1) {
            if (index.GetFinitePart() == 1){
                return appended;
            } else {
                throw IndexOutOfRange("AppendGenerator::Get: index out of range");
            }
        } else {
            throw IndexOutOfRange("AppendGenerator::Get: index out of range");
        }

        return gen->Get(index);
    }
    
    int materializedCount() const override {
        return 0;
    }
};

#endif