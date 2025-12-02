#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include <iostream>

class Character {
protected:
    std::string name; // Character name
    int health; // current health
    int max_health; // max health
    int attack_power; // damage a player can deal
    int x, y; // Character coordinates on map

public:
    // Constructor to initialize new character
    Character(std::string name, int health, int attack_power);

    // Destructor - important for freeing up the memory of the pointers to Character that point to derived classes
    virtual ~Character();

    // Combat methods
    virtual void take_damage(int damage); // reduces character's health
    virtual int get_attack_power() const = 0; // Pure virtual function

    // Status methods
    bool is_alive() const; // checks if characters health is greater than 0
    virtual void display_status() const; // prints the characters name and health

    // Position methods
    void set_position(int x, int y); // sets the characters position
    int get_x() const; // TODO
    int get_y() const; // TODO

    // Getters
    std::string get_name() const; // TODO
    int get_health() const; // TODO
    int get_max_health() const; // TODO
};

#endif