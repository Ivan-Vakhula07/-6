#pragma once
#include <iostream>
#include <string>
#include <utility>

class Storage {
protected:
    static const int MAX_ITEMS = 100;
    std::pair<int, std::string> items[MAX_ITEMS];
    int itemCount = 0;
    std::string type;

public:
    std::string name;
    static int count;

    Storage();
    Storage(std::string n, std::string t);
    virtual ~Storage();

    virtual int addItem(int inventoryNumber);
    virtual int addItem(const std::string& itemName);

    void display() const;
    void inputFromKeyboard();
};
