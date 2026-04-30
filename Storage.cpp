#include "Storage.h"

int Storage::count = 0;

Storage::Storage() : name("Default"), type("General") {
    count++;
}

Storage::Storage(std::string n, std::string t) : name(n), type(t) {
    count++;
}

Storage::~Storage() {
    count--;
}

int Storage::addItem(int inventoryNumber) {
    if (itemCount < MAX_ITEMS) {
        items[itemCount++] = { inventoryNumber, "Unknown" };
        return itemCount;
    }
    return -1;
}

int Storage::addItem(const std::string& itemName) {
    if (itemCount < MAX_ITEMS) {
        items[itemCount] = { itemCount + 1, itemName };
        itemCount++;
        return itemCount;
    }
    return -1;
}

void Storage::display() const {
    std::cout << "\nStorage Information:\n";
    std::cout << "Name: " << name << "\n";
    std::cout << "Type: " << type << "\n";
    std::cout << "Items (" << itemCount << "):\n";
    for (int i = 0; i < itemCount; ++i) {
        std::cout << "  " << items[i].first << ": " << items[i].second << "\n";
    }
}

void Storage::inputFromKeyboard() {
    std::cout << "\nEnter storage data:\n";
    std::cout << "Name: ";
    std::getline(std::cin, name);
    std::cout << "Type: ";
    std::getline(std::cin, type);

    std::cout << "Number of items: ";
    int numItems;
    std::cin >> numItems;
    std::cin.ignore();

    for (int i = 0; i < numItems; ++i) {
        std::cout << "Item " << (i + 1) << ": ";
        std::string itemName;
        std::getline(std::cin, itemName);
        addItem(itemName);
    }
}
