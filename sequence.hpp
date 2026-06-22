#ifndef SEQUENCE_HPP
#define SEQUENCE_HPP

#include "ordinal.hpp"

template <typename T>
class Sequence {
public:
    virtual ~Sequence() = default;

    virtual const T& Get(int index) const = 0;
    virtual const T& Get(const Ordinal& index) const = 0;
    virtual Ordinal GetLength() const = 0;

    bool IsInfinite() const {
        return GetLength().IsInfinite();
    }

    bool IsEmpty() const {
        return GetLength() == Ordinal(0);
    }

    virtual Sequence<T>* Append(const T& item) const = 0;
    virtual Sequence<T>* Concat(Sequence<T>* sequence) = 0;

    virtual Sequence<T>* Clone() const = 0;
    virtual Sequence<T>* CreateEmpty() const = 0;
};

#endif