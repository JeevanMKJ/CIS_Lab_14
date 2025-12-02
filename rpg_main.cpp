#include "Game.h"
#include <cstdlib>
#include <ctime>

int main() {
    // Seed random number generator for random combat mechanic
    srand(time(0));

    // Create and run the game
    Game game;
    game.run();

    return 0;
}
