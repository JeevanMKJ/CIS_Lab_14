#ifndef PLAYER_H
#define PLAYER_H

#include "Character.h"
#include "Inventory.h"

class Player : public Character { // Player inherits protected and public members from Character
private:
    Inventory inventory; // holds Player items
    int level;
    int experience;
    int exp_to_next_level;

public:
    // Constructor calls the base class Character class constructor
    Player(std::string name, int health, int attack_power);

    // Destructor - is not strictly necessary. Used here to print a message only
    ~Player();

    // OVERRIDE - overridden virtual functions
    int get_attack_power() const override;
    void display_status() const override;
    void take_damage(int damage) override;

    void gain_exp(int exp); // adds experience points and calls level_up() function if needed
    void level_up(); // increases players level and stats

    void show_inventory() const; // displays players inventory content
    Player& operator+=(const Item& item); // overloaded operator that adds an item to the inventory

    // Getters
    int get_level() const;
    int get_exp() const;
};

#endif