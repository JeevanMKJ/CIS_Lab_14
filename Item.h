#ifndef ITEM_H
#define ITEM_H

#include <string>
#include <ostream>

// Enum for different item types
enum ItemType {
    CONSUMABLE,
    WEAPON,
    ARMOR,
    QUEST_ITEM
};

// This class represents items that can be gathered in the game
class Item {
private:
    static int total_items; // STATIC MEMBER VARIABLE - is shared among all Item class instances/objects, keeping track of the number of items created.
    std::string name; // item name
    int value; // item value, e.g. in gold
    ItemType type; // item type
    int attack_bonus; // For weapons - bonus to attack power

public:
    // Constructor with item type support
    Item(std::string name = "Scrap", int value = 0,
         ItemType type = CONSUMABLE, int attack_bonus = 0);

    static int get_total_items(); // STATIC MEMBER FUNCTION - used to access static the total_items variable

    // Getter methods
    std::string get_name() const { return name; }
    int get_value() const { return value; }
    ItemType get_type() const { return type; }
    int get_attack_bonus() const { return attack_bonus; }

    friend std::ostream& operator<<(std::ostream& out, const Item& item); // OPERATOR OVERLOADING - Here the << operator is declared as a friend of the class
};                                                                        // so it can read item.name and item.value

#endif //ITEM_H