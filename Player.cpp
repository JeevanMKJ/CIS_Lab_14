#include "Player.h"
#include <iostream>

Player::Player(std::string name, int health, int attack_power)
    : Character(name, health, attack_power), inventory(10), level(1), experience(0), exp_to_next_level(50) {
    std::cout << "Player created at level " << level << std::endl;
}

Player::~Player() {
    std::cout << "Player " << name << " has left the game" << std::endl;
}

int Player::get_attack_power() const {
    return attack_power + inventory.get_total_attack_bonus();
}

void Player::display_status() const {
    Character::display_status();
    std::cout << "  Level: " << level << " | EXP: " << experience << "/" << exp_to_next_level << std::endl;
}

void Player::take_damage(int damage) {
    Character::take_damage(damage);
    if (health <= 0) {
        std::cout << "Game Over! " << name << " has fallen..." << std::endl;
    }
}

void Player::gain_exp(int exp) {
    experience += exp;
    std::cout << name << " gains " << exp << " EXP!" << std::endl;
    if (experience >= exp_to_next_level) {
        level_up();
    }
}

void Player::level_up() {
    level++;
    max_health += 10;
    attack_power += 2;
    health = max_health;
    experience = 0;
    exp_to_next_level = level * 50;
    std::cout << "LEVEL UP! " << name << " is now level " << level << "!" << std::endl;
}

void Player::show_inventory() const {
    inventory.display();
}

Player& Player::operator+=(const Item& item) {
    inventory.add_item(item);
    return *this;
}

int Player::get_level() const {
    return level;
}

int Player::get_exp() const {
    return experience;
}
