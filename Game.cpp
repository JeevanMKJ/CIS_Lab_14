#include "Game.h"
#include <iostream>
#include <cctype>

Game::Game() 
    : player("Hero", 100, 15), 
      game_map(20, 12) {
    
    // Initialize simple variables here
    running = true;
    enemies_defeated = 0;

    // Start at 1,1
    player.set_position(1, 1);

    // Starting gear
    Item sword("Iron Sword", 50, WEAPON, 5);
    player += sword;

    // Add enemies
    Enemy* goblin = new Enemy("Goblin", 30, 8, 25, 'g');
    goblin->set_position(5, 5);
    enemies.push_back(goblin);

    Enemy* orc = new Enemy("Orc", 50, 12, 40, 'O');
    orc->set_position(15, 8);
    enemies.push_back(orc);

    // Add merchant
    std::vector<std::string> merchant_dialogue = {
        "Welcome, traveler!",
        "Browse my wares.",
        "Come back soon!"
    };
    NPC* merchant = new NPC("Merchant", merchant_dialogue);
    merchant->set_position(10, 3);
    npcs.push_back(merchant);

    std::cout << "\n=== CONSOLE RPG ===\n";
    std::cout << "Commands: W/A/S/D to move, I for inventory, Q to quit\n";
    std::cout << "Defeat all enemies to win!\n\n";
}

Game::~Game() {
    // clean up memory
    for (size_t i = 0; i < enemies.size(); i++) {
        delete enemies[i];
    }

    for (size_t i = 0; i < npcs.size(); i++) {
        delete npcs[i];
    }
}

bool Game::combat(Enemy* enemy) {
    std::cout << "\n=== COMBAT START ===\n";
    std::cout << "You encounter a " << enemy->get_name() << "!\n\n";

    while (player.is_alive() && enemy->is_alive()) {
        // Player turn
        std::cout << player.get_name() << " attacks!\n";
        int player_damage = player.get_attack_power();
        enemy->take_damage(player_damage);

        if (!enemy->is_alive()) {
            std::cout << "\nVictory! " << enemy->get_name() << " defeated!\n";
            player.gain_exp(enemy->get_exp_reward());
            return true;
        }

        // Enemy turn
        std::cout << "\n" << enemy->get_name() << " counterattacks!\n";
        int enemy_damage = enemy->get_attack_power();
        player.take_damage(enemy_damage);

        if (!player.is_alive()) {
            std::cout << "\n=== GAME OVER ===\n";
            std::cout << "You have been defeated...\n";
            return false;
        }

        std::cout << "\n";
    }

    return false;
}

void Game::interact_with_npc(NPC* npc) {
    std::cout << "\n=== NPC Interaction ===\n";
    std::cout << "You meet " << npc->get_name() << "\n";
    npc->speak();
    std::cout << "\n";
}

void Game::run() {
    while (running) {
        system("clear");

        game_map.draw(&player, enemies, npcs);

        std::cout << "\n";
        player.display_status();
        std::cout << "Enemies defeated: " << enemies_defeated << "/" << enemies.size() << "\n\n";

        process_input();

        // Win condition
        if (enemies_defeated >= (int)enemies.size()) {
            std::cout << "\n=== VICTORY ===\n";
            std::cout << "You have defeated all enemies!\n";
            std::cout << "Game complete!\n\n";
            std::cout << "Final Stats:\n";
            player.display_status();
            running = false;
        }
    }
}

void Game::process_input() {
    std::cout << "Enter command (WASD to move, I for inventory, Q to quit): ";
    char input;
    std::cin >> input;

    switch (toupper(input)) {
        case 'I':
            player.show_inventory();
            std::cout << "\nPress Enter to continue...";
            std::cin.ignore();
            std::cin.get();
            return;
        case 'Q':
            std::cout << "\nThanks for playing!\n";
            running = false;
            return;
    }

    int next_x = player.get_x();
    int next_y = player.get_y();

    switch (toupper(input)) {
        case 'W': next_y--; break;
        case 'A': next_x--; break;
        case 'S': next_y++; break;
        case 'D': next_x++; break;
        default:
            std::cout << "Invalid command!" << std::endl;
            std::cin.ignore();
            std::cin.get();
            return;
    }

    if (game_map.is_wall(next_x, next_y)) {
        std::cout << "Can't move there - it's a wall!\n";
        std::cin.ignore();
        std::cin.get();
        return;
    }

    bool found_character = false;

    // check for enemies
    for (size_t i = 0; i < enemies.size(); i++) {
        if (enemies[i]->get_x() == next_x && enemies[i]->get_y() == next_y && enemies[i]->is_alive()) {
            if (combat(enemies[i])) {
                enemies_defeated++;
                player.set_position(next_x, next_y);
            } else {
                running = false;
            }
            found_character = true;
            std::cout << "Press Enter to continue...";
            std::cin.ignore();
            std::cin.get();
            break;
        }
    }

    if (!found_character) {
        // check for NPCs
        for (size_t i = 0; i < npcs.size(); i++) {
            if (npcs[i]->get_x() == next_x && npcs[i]->get_y() == next_y) {
                interact_with_npc(npcs[i]);
                found_character = true;
                std::cout << "Press Enter to continue...";
                std::cin.ignore();
                std::cin.get();
                break;
            }
        }
    }

    if (!found_character) {
        player.set_position(next_x, next_y);
    }
}