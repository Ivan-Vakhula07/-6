#include "EnhancedStorage.h"
#include <sstream>

int EnhancedStorage::totalObjects = 0;

EnhancedStorage::EnhancedStorage() : id(totalObjects++) {}

EnhancedStorage::EnhancedStorage(std::string n, std::string t)
    : Storage(n, t), id(totalObjects++) {}

int EnhancedStorage::getCurrentNumber() const {
    return id;
}

int EnhancedStorage::getTotalCount() const {
    return totalObjects;
}

std::string EnhancedStorage::toString() const {
    std::string result = name + "\n" + type + "\n" + std::to_string(id) + "\n";
    for (int i = 0; i < itemCount; ++i) {
        result += std::to_string(items[i].first) + "," + items[i].second + "\n";
    }
    return result;
}

void EnhancedStorage::fromString(const std::string& str) {
    std::istringstream stream(str);
    std::getline(stream, name);
    std::getline(stream, type);
    stream >> id;
    stream.ignore();

    itemCount = 0;
    std::string line;
    while (std::getline(stream, line) && itemCount < MAX_ITEMS) {
        size_t commaPos = line.find(',');
        if (commaPos != std::string::npos) {
            int itemId = std::stoi(line.substr(0, commaPos));
            std::string itemName = line.substr(commaPos + 1);
            items[itemCount++] = { itemId, itemName };
        }
    }
}

void EnhancedStorage::inputEnhancedStorage() {
    inputFromKeyboard();
}

