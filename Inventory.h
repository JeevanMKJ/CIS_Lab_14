#ifndef INVENTORY_H
#define INVENTORY_H

#include "Item.h"
#include <string>

// Manages Item objects
class Inventory {
private:
    Item* items; // pointer to a dynamically allocated array of Items
    int capacity; // max number of items the inventory can hold
    int item_count; // current number of items in inventory
    std::string owner_name;

public:
    // Overloaded Constructor
    Inventory(int capacity = 5); // DYNAMIC MEMORY ALLOCATION - Inventory(int capacity = 5) uses new Item[capacity]
                                 // to allocate memory on the heap

    // Destructor - uses delete[] items to free up memory
    ~Inventory();

    // COPY CONSTRUCTOR - deep copy is created. IMPORTANT. Necessary for the class dynamic memory management.
    Inventory(const Inventory& other); // A default (shallow) copy would just copy the pointer items, leading to two Inventory objects pointing to the same memory,
                                       // which would cause a crash when one of them is destroyed(adouble-free error)

    bool add_item(const Item& item);
    void display() const;

    // NEW METHOD - calculates total attack bonus from all weapons in inventory
    int get_total_attack_bonus() const;
};

#endif //INVENTORY_H