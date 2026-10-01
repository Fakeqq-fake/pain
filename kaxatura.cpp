#include <iostream>
#include <string>


class Item {
private:
    std::string name;
    double price;

public:
    Item(const std::string& name, double price)
        : name(name), price(price) {
        std::cout << "Система: Создан товар " << name << std::endl;
    }

    ~Item() {
        std::cout << "Система: Память освобождена для " << name << std::endl;
    }

    void printInfo() const {
        std::cout << "Название: " << name << ", Цена: " << price << std::endl;
    }

    std::string getName() const {
        return name;
    }

    Item() = default;
};

class Warehouse {
private:
    const int MAX_ITEMS = 10;
    Item* items;
    int currentCount;

public:
    Warehouse() {
        items = new Item[MAX_ITEMS];
        currentCount = 0;
    }

    ~Warehouse() {
        delete[] items;
    }

    void addItem(const std::string& name, double price) {
        if (currentCount < MAX_ITEMS) {
            items[currentCount++] = Item(name, price);
            std::cout << "Товар добавлен в склад\n";
        }
        else {
            std::cout << "Склад заполнен\n";
        }
    }

    void printAllItems() const {
        for (int i = 0; i < currentCount; ++i) {
            items[i].printInfo();
        }
    }

    Item* findItem(const std::string& name) {
        for (int i = 0; i < currentCount; ++i) {
            if (items[i].getName() == name) {
                return &items[i];
            }
        }
        return nullptr;
    }
};

int main() {

    setlocale(LC_ALL, "RU");

    Warehouse warehouse;

    warehouse.addItem("Ноутбук", 50000);
    warehouse.addItem("Смартфон", 20000);

    warehouse.printAllItems();

    Item* foundItem = warehouse.findItem("Ноутбук");
    if (foundItem != nullptr) {
        foundItem->printInfo();
    }

    return 0;
}
