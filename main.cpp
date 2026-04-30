#include <iostream>
#include <algorithm>
#include "EnhancedStorage.h"
#include "Interfaces.h"

// Sorting function
void sortStorages(IAutoNumber* storages[], int size) {
    std::sort(storages, storages + size, [](IAutoNumber* a, IAutoNumber* b) {
        return a->getCurrentNumber() < b->getCurrentNumber();
        });
}

// Function to display object as string
void displayAsString(IStringConvertible* obj) {
    std::cout << "\nSerialized Object:\n" << obj->toString();
}

int main() {
    std::cout << "Lab Work #6: Multiple Inheritance\n\n";

    // Creating storage instances with input
    EnhancedStorage storage1;
    std::cout << "\nEnter data for storage 1:";
    storage1.inputEnhancedStorage();

    EnhancedStorage storage2;
    std::cout << "\nEnter data for storage 2:";
    storage2.inputEnhancedStorage();

    // Displaying storage information
    storage1.display();
    std::cout << "\nStorage ID: " << storage1.getCurrentNumber();
    std::cout << "\nTotal objects: " << storage1.getTotalCount() << "\n";

    storage2.display();
    std::cout << "\nStorage ID: " << storage2.getCurrentNumber();
    std::cout << "\nTotal objects: " << storage2.getTotalCount() << "\n";

    // Sorting storages by ID
    IAutoNumber* storages[] = { &storage1, &storage2 };
    sortStorages(storages, 2);

    std::cout << "\nSorted storages by ID:\n";
    for (auto* storage : storages) {
        std::cout << "Storage ID: " << storage->getCurrentNumber() << "\n";
    }

    // Serialization/Deserialization
    std::string serialized = storage1.toString();
    EnhancedStorage storage3;
    storage3.fromString(serialized);

    std::cout << "\nDeserialized storage (copy of the first storage):";
    storage3.display();

    // Demonstrating polymorphic I/O function
    displayAsString(&storage1);

    return 0;
}
