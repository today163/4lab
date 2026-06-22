#ifndef GENERATOR_HPP
#define GENERATOR_HPP

#include "ordinal.hpp"

template <typename T>
class Generator {
public:
    virtual ~Generator() = default;

    virtual const T& Get(int index) = 0;

    virtual const T& Get(const Ordinal& index) = 0;

    virtual int materializedCount() const = 0; 
};

#endif