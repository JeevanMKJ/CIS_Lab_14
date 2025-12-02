#ifndef ENEMY_H
#define ENEMY_H

#include "Character.h"
// Enemy is a non-user controlled character
class Enemy : public Character { // Enemy inherits protected and public members from Character
protected:
    int exp_reward; // amount the user played Player Character gains for defeating this non-user Character
    char symbol; // symbol/character used to denote the enemy on the map

public:
    Enemy(std::string name, int health, int attack_power, // Constructor
          int exp_reward, char symbol);

    ~Enemy();

    // OVERRIDE - overridden virtual functions
    int get_attack_power() const override;
    void display_status() const override;
    void take_damage(int damage) override;

    // Getters
    int get_exp_reward() const; // returns the experience reward the Player Character gets for defeating the Enemy Character
    char get_symbol() const;
};

#endif