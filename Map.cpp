#include "Map.h"
#include "Enemy.h"
#include "NPC.h"
#include <iostream>

Map::Map(int width, int height)
    : width(width),
      height(height) {
    
    grid = new char*[height];

    for (int i = 0; i < height; i++) {
        grid[i] = new char[width];
    }

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (y == 0 || y == height - 1 || x == 0 || x == width - 1) {
                grid[y][x] = '#';
            } else {
                grid[y][x] = '.';
            }
        }
    }
}

Map::~Map() {
    for (int i = 0; i < height; ++i) {
        delete[] grid[i];
    }
    delete[] grid;
}

void Map::draw(Character* player, const std::vector<Enemy*>& enemies, const std::vector<NPC*>& npcs) const {
    int player_x = player->get_x();
    int player_y = player->get_y();

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            
            if (x == player_x && y == player_y) {
                std::cout << '@';
            } else {
                bool found = false;

                for (size_t i = 0; i < enemies.size(); i++) {
                    if (enemies[i]->get_x() == x && enemies[i]->get_y() == y && enemies[i]->is_alive()) {
                        std::cout << enemies[i]->get_symbol();
                        found = true;
                        break;
                    }
                }

                if (!found) {
                    for (size_t i = 0; i < npcs.size(); i++) {
                        if (npcs[i]->get_x() == x && npcs[i]->get_y() == y) {
                            std::cout << 'N';
                            found = true;
                            break;
                        }
                    }
                }

                if (!found) {
                    std::cout << grid[y][x];
                }
            }
        }
        std::cout << std::endl;
    }
}

bool Map::is_wall(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        return true;
    }
    return grid[y][x] == '#';
}

void Map::set_symbol(int x, int y, char symbol) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        grid[y][x] = symbol;
    }
}
