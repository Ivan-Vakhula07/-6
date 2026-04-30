#pragma once
#include <string>

class IAutoNumber {
public:
    virtual int getCurrentNumber() const = 0;
    virtual int getTotalCount() const = 0;
    virtual ~IAutoNumber() = default;
};

class IStringConvertible {
public:
    virtual std::string toString() const = 0;
    virtual void fromString(const std::string& str) = 0;
    virtual ~IStringConvertible() = default;
};
