#include <iostream>
#include "Inventory.h"
#include "Item.h"

Inventory::Inventory(int capacity)
    : capacity(capacity), item_count(0) {
    items = new Item[capacity];
}

Inventory::~Inventory() {
    delete[] items;
}

Inventory::Inventory(const Inventory& other)
    : capacity(other.capacity),
      item_count(other.item_count) {
    items = new Item[capacity];
    for (int i = 0; i < item_count; i++) {
        items[i] = other.items[i];
    }
}

bool Inventory::add_item(const Item& item) {
    if (item_count < capacity) {
        items[item_count] = item;
        item_count++;
        return true;
    } else {
        return false;
    }
}

void Inventory::display() const {
    std::cout << "Inventory (" << item_count << "/" << capacity << "):";
    if (item_count == 0) {
        std::cout << " Empty inventory.";
    } else {
        for (int i = 0; i < item_count; i++) {
            std::cout  <<  "\n " << items[i];
        }
    }
}

int Inventory::get_total_attack_bonus() const {
    int total_bonus = 0;
    for (int i = 0; i < item_count; i++) {
        if (items[i].get_type() == WEAPON) {
            total_bonus += items[i].get_attack_bonus();
        }
    }
    return total_bonus;
}