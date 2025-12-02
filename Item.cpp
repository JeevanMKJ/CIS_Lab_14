#include "Item.h"
#include <iostream>
#include <ostream>
#include <string>

int Item::total_items = 0;

Item::Item(std::string name, int value, ItemType type, int attack_bonus) {
    this->name = name;
    this->value = value;
    this->type = type;
    this->attack_bonus = attack_bonus;

    if (name != "Scrap") {
        Item::total_items += 1;
    }

    if (type == WEAPON) {
        std::cout << "Weapon created: " << name << " (+" << attack_bonus << " ATK)" << std::endl;
    } else {
        std::cout << "An item was created: " << name << std::endl;
    }
}

int Item::get_total_items() {
    return total_items;
}

std::ostream& operator<<(std::ostream& out, const Item& item) {
    out << item.name << " (Value: " << item.value << ")";
    if (item.type == WEAPON && item.attack_bonus > 0) {
        out << " [+" << item.attack_bonus << " ATK]";
    }
    return out;
}
