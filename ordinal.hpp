#ifndef ORDINAL_HPP
#define ORDINAL_HPP

#include <iostream>
#include "exceptions.hpp"

class Ordinal {
private:
    int omegaPart;
    int finitePart;

public:
    explicit Ordinal(int value = 0) : omegaPart(0), finitePart(value) {
        if (value < 0)
            throw BadCapacity("Ordinal: negative value");
    }

    Ordinal(int omega, int finite) : omegaPart(omega), finitePart(finite) {
        if (omega < 0 || finite < 0)
            throw BadCapacity("Ordinal: negative part");
    }

    static Ordinal Infinity() {
        return Ordinal(1, 0);
    }

    int GetOmegaPart() const {
        return omegaPart;
    }

    int GetFinitePart() const {
        return finitePart;
    }

    bool IsInfinite() const {
        return omegaPart > 0;
    }

    Ordinal Next() const {
        return Ordinal(omegaPart, finitePart + 1);
    }

    Ordinal operator+(const Ordinal& other) const {
        if (other.omegaPart == 0)
            return Ordinal(omegaPart, finitePart + other.finitePart);

        return Ordinal(omegaPart + other.omegaPart, other.finitePart);
    }

    bool operator==(const Ordinal& other) const {
        return omegaPart == other.omegaPart &&
               finitePart == other.finitePart;
    }

    bool operator!=(const Ordinal& other) const {
        return !(*this == other);
    }

    bool operator<(const Ordinal& other) const {
        if (omegaPart < other.omegaPart)
            return true;

        if (omegaPart > other.omegaPart)
            return false;

        return finitePart < other.finitePart;
    }

    bool operator>(const Ordinal& other) const {
        return other < *this;
    }

    bool operator<=(const Ordinal& other) const {
        return !(*this > other);
    }

    bool operator>=(const Ordinal& other) const {
        return !(*this < other);
    }
};

std::ostream& operator<<(std::ostream& out, const Ordinal& value) {
    if (value.GetOmegaPart() == 0) {
        out << value.GetFinitePart();
        return out;
    }

    if (value.GetOmegaPart() == 1)
        out << "omega";
    else
        out << "omega*" << value.GetOmegaPart();

    if (value.GetFinitePart() > 0)
        out << " + " << value.GetFinitePart();

    return out;
}

#endif