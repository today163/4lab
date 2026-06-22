#ifndef FUNCTIONGENERATOR_HPP
#define FUNCTIONGENERATOR_HPP

#include "generator.hpp"
#include <functional>

template <typename T>
class FunctionGenerator : public Generator<T> {
private:
    std::function<T(int)> rule;
public:
    FunctionGenerator(std::function<T(int)> f) : rule(f) {}

    T get(int index) override {
        return rule(index);
    }
};

#endif