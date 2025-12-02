#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Enemy.h"
#include "NPC.h"
#include "Map.h"
#include "Item.h"
#include <vector>

// Game class manages main game loop as well input commands.
class Game {
private:
    Player player; // Player object
    Map game_map; // Map object
    bool running; // boolean for main game loop
    std::vector<Enemy*> enemies; // Track enemies
    std::vector<NPC*> npcs; // Track NPCs
    int enemies_defeated; // Track victory condition

    // Helper methods
    void process_input(); // reads in input (character), updates player position, game state
    bool combat(Enemy* enemy); // Combat
    void interact_with_npc(NPC* npc); // NPC dialogue

public:
    Game(); // Constructor
    ~Game(); // Destructor
    void run(); // contains main while loop (each iteration it draws map and processes user input)
};

#endif // GAME_H