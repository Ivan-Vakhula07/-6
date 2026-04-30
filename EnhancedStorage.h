#pragma once
#include "Storage.h"
#include "Interfaces.h"

class EnhancedStorage : public Storage, public IAutoNumber, public IStringConvertible {
    static int totalObjects;
    int id;

public:
    EnhancedStorage();
    EnhancedStorage(std::string n, std::string t);

    int getCurrentNumber() const override;
    int getTotalCount() const override;

    std::string toString() const override;
    void fromString(const std::string& str) override;

    void inputEnhancedStorage();
};
