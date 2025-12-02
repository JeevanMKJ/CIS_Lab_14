#include "Enemy.h"
#include <iostream>
#include <cstdlib>

Enemy::Enemy(std::string name, int health, int attack_power, int exp_reward, char symbol)
    : Character(name, health, attack_power), exp_reward(exp_reward), symbol(symbol) {
    std::cout << "Enemy " << name << " appears!" << std::endl;
}

Enemy::~Enemy() {
    std::cout << "Enemy " << name << " has been defeated!" << std::endl;
}

int Enemy::get_attack_power() const {
    return attack_power;
}

void Enemy::display_status() const {
    std::cout << "ENEMY: " << name << " - HP: " << health << "/" << max_health
              << ", Attack: " << attack_power << ", EXP Reward: " << exp_reward << std::endl;
}

void Enemy::take_damage(int damage) {
    if (rand() % 100 < 10) {
        damage = damage / 2;
        std::cout << name << " blocks some of the damage!" << std::endl;
    }
    Character::take_damage(damage);
}

int Enemy::get_exp_reward() const {
    return exp_reward;
}

char Enemy::get_symbol() const {
    return symbol;
}