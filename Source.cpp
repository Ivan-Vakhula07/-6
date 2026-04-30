#include <iostream>
#include <string>
#include <algorithm>
#include <sstream>

using namespace std;

// Interface for automatic numbering
class IAutoNumber {
public:
    virtual int getCurrentNumber() const = 0;
    virtual int getTotalCount() const = 0;
    virtual ~IAutoNumber() = default;
};

// Interface for string conversion
class IStringConvertible {
public:
    virtual std::string toString() const = 0;
    virtual void fromString(const std::string& str) = 0;
    virtual ~IStringConvertible() = default;
};

// Потоковий оператор виводу для IStringConvertible
ostream& operator<<(ostream& os, const IStringConvertible& obj) {
    os << obj.toString();
    return os;
}

// Потоковий оператор вводу для IStringConvertible
istream& operator>>(istream& is, IStringConvertible& obj) {
    std::ostringstream buffer;
    buffer << is.rdbuf(); // зчитуємо все з потоку
    obj.fromString(buffer.str());
    return is;
}

// Базовий клас
class Storage {
protected:
    static const int MAX_ITEMS = 100;
    std::pair<int, std::string> items[MAX_ITEMS];
    int itemCount = 0;
    std::string type;

public:
    std::string name;
    static int count;

    Storage() : name("Default"), type("General") { count++; }
    Storage(std::string n, std::string t) : name(n), type(t) { count++; }
    virtual ~Storage() { count--; }

    void addItem(int inventoryNumber) {
        if (itemCount < MAX_ITEMS) {
            items[itemCount++] = { inventoryNumber, "Unknown" };
        }
    }

    void addItem(const std::string& itemName) {
        if (itemCount < MAX_ITEMS) {
            items[itemCount] = { itemCount + 1, itemName };
            itemCount++;
        }
    }

    void display() const {
        cout << "\nStorage Information:\n";
        cout << "Name: " << name << "\n";
        cout << "Type: " << type << "\n";
        cout << "Items (" << itemCount << "):\n";
        for (int i = 0; i < itemCount; ++i) {
            cout << "  " << items[i].first << ": " << items[i].second << "\n";
        }
    }

    void inputFromKeyboard() {
        cout << "\nEnter storage data:\n";
        cout << "Name: ";
        getline(cin, name);
        cout << "Type: ";
        getline(cin, type);

        cout << "Number of items: ";
        int numItems;
        cin >> numItems;
        cin.ignore(); // Clear buffer

        for (int i = 0; i < numItems; ++i) {
            cout << "Item " << (i + 1) << ": ";
            string itemName;
            getline(cin, itemName);
            addItem(itemName);
        }
    }
};

int Storage::count = 0;

// Клас з множинним наслідуванням
class EnhancedStorage : public Storage, public IAutoNumber, public IStringConvertible {
    static int totalObjects;
    int id;

public:
    EnhancedStorage() : id(totalObjects++) {}
    EnhancedStorage(std::string n, std::string t) : Storage(n, t), id(totalObjects++) {}

    // IAutoNumber
    int getCurrentNumber() const override { return id; }
    int getTotalCount() const override { return totalObjects; }

    // IStringConvertible
    std::string toString() const override {
        string result = name + "\n" + type + "\n" + to_string(id) + "\n";
        for (int i = 0; i < itemCount; ++i) {
            result += to_string(items[i].first) + "," + items[i].second + "\n";
        }
        return result;
    }

    void fromString(const std::string& str) override {
        size_t pos = 0;
        size_t next = str.find('\n', pos);
        name = str.substr(pos, next - pos);

        pos = next + 1;
        next = str.find('\n', pos);
        type = str.substr(pos, next - pos);

        pos = next + 1;
        next = str.find('\n', pos);
        id = stoi(str.substr(pos, next - pos));

        pos = next + 1;
        itemCount = 0;
        while (pos < str.length() && itemCount < MAX_ITEMS) {
            next = str.find(',', pos);
            if (next == string::npos) break;

            int itemId = stoi(str.substr(pos, next - pos));

            pos = next + 1;
            next = str.find('\n', pos);
            if (next == string::npos) break;
            string itemName = str.substr(pos, next - pos);

            items[itemCount++] = { itemId, itemName };
            pos = next + 1;
        }
    }

    void inputEnhancedStorage() {
        inputFromKeyboard();
    }
};

int EnhancedStorage::totalObjects = 0;

// Функція сортування масиву по номерах
void sortStorages(IAutoNumber* storages[], int size) {
    sort(storages, storages + size, [](IAutoNumber* a, IAutoNumber* b) {
        return a->getCurrentNumber() < b->getCurrentNumber();
        });
}

int main() {
    cout << "Lab Work #6: Multiple Inheritance\n\n";

    // Введення з клавіатури
    EnhancedStorage storage1;
    cout << "\nEnter data for storage 1:";
    storage1.inputEnhancedStorage();

    EnhancedStorage storage2;
    cout << "\nEnter data for storage 2:";
    storage2.inputEnhancedStorage();

    // Вивід
    storage1.display();
    cout << "\nStorage ID: " << storage1.getCurrentNumber();
    cout << "\nTotal objects: " << storage1.getTotalCount() << "\n";

    storage2.display();
    cout << "\nStorage ID: " << storage2.getCurrentNumber();
    cout << "\nTotal objects: " << storage2.getTotalCount() << "\n";

    // Сортування
    IAutoNumber* storages[] = { &storage1, &storage2 };
    sortStorages(storages, 2);

    cout << "\nSorted storages by ID:\n";
    for (auto* storage : storages) {
        cout << "Storage ID: " << storage->getCurrentNumber() << "\n";
    }

    // Серіалізація/Десеріалізація через потоки
    cout << "\nSerialized Storage 1 (via operator<<):\n";
    cout << storage1;

    stringstream ss;
    ss << storage1;

    EnhancedStorage storage3;
    ss >> storage3;

    cout << "\nDeserialized storage (copy of the first storage):";
    storage3.display();

    return 0;
}