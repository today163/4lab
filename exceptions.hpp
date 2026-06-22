#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP

#include <stdexcept>
#include <string>

class IndexOutOfRange : public std::out_of_range {
public:
    explicit IndexOutOfRange(const std::string& msg) : std::out_of_range(msg) {}
};

class OutOfCash : public std::out_of_range {
public:
    explicit OutOfCash(const std::string& msg) : std::out_of_range(msg) {}
};

class BadCapacity : public std::invalid_argument {
public:
    explicit BadCapacity(const std::string& msg) : std::invalid_argument(msg) {}
};


#endif