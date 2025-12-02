#include "Character.h"
#include <iostream>

Character::Character(std::string name, int health, int attack_power)
    : name(name), health(health), max_health(health), attack_power(attack_power), x(0), y(0) {
    std::cout << "Character " << name << " created." << std::endl;
}

Character::~Character() {
    std::cout << "Character " << name << " destroyed." << std::endl;
}

void Character::take_damage(int damage) {
    health -= damage;
    if (health < 0) {
        health = 0;
    }
    std::cout << name << " takes " << damage << " damage!" << std::endl;
}

bool Character::is_alive() const {
    return health > 0;
}

void Character::display_status() const {
    std::cout << "[" << name << "] - HP: " << health << "/" << max_health << std::endl;
}

void Character::set_position(int x, int y) {
    this->x = x;
    this->y = y;
}

std::string Character::get_name() const {
    return name;
}

int Character::get_health() const {
    return health;
}

int Character::get_max_health() const {
    return max_health;
}

int Character::get_x() const {
    return x;
}

int Character::get_y() const {
    return y;
}