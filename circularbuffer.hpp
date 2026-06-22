#ifndef CIRCULARBUFFER_HPP
#define CIRCULARBUFFER_HPP

#include "dynamicarray.hpp"
#include "exceptions.hpp"

template <typename T>
class CircularBuffer {
private:
    DynamicArray<T> data;
    int capacity;
    int start;
    int totalAdded;

public:
    CircularBuffer(int cap) : capacity(cap), start(0), totalAdded(0) {
        if (cap <= 0) throw BadCapacity("bad capacity");
        data.Resize(capacity);
    }

    void Add(const T& value) {
        int phys = totalAdded % capacity;
        data.Set(phys, value);
        ++totalAdded;
        if (totalAdded > capacity) {
            start = totalAdded - capacity;
        }
    }

    const T& Get(int logicalIndex) const {
        if (!Has(logicalIndex))
            throw IndexOutOfRange("CircularBuffer::Get: index out of window");
        int offset = logicalIndex - start;
        int phys = (start + offset) % capacity;
        return data[phys];
    }

    void Set(int logicalIndex, const T& value) {
        if (!Has(logicalIndex))
            throw IndexOutOfRange("CircularBuffer::Set: index out of window");
        int offset = logicalIndex - start;
        int phys = (start + offset) % capacity;
        data.Set(phys, value);
    }

    bool Has(int logicalIndex) const {
        return (logicalIndex >= start && logicalIndex < totalAdded);
    }

    int GetStart() const { return start; }
    int GetSize() const {
        return (totalAdded > capacity) ? capacity : totalAdded;
    }
    int GetCapacity() const { return capacity; }
};

#endif