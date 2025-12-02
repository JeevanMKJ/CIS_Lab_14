#ifndef MAP_H
#define MAP_H

#include "Character.h"
#include <vector>

// Forward declarations
class Enemy;
class NPC;

// Class represents the game world
class Map {
private:
    char** grid; // pointer to a pointer, representing a 2D dynamic array for the map grid
    int width; // map dimensions
    int height; // map dimensions

public:
    // Constructor allocates a 2D Dynamic Array.
    Map(int width, int height);
    // It first allocates an array of char* pointers, and then for each of those pointers, it allocates an array of chars.
    // The destructor carefully deallocates this memory in the reverse order to prevent leaks.

    // Destructor
    ~Map();

    // MODIFIED: draw() now takes character lists to display
    void draw(Character* player, const std::vector<Enemy*>& enemies, const std::vector<NPC*>& npcs) const;

    bool is_wall(int x, int y) const; // render the map to the console, draw walls, draw field, load player position (@).

    void set_symbol(int x, int y, char symbol); // check if a coordinate is a wall

    // Getters
    int get_width() const { return width; }
    int get_height() const { return height; }
};

#endif // MAP_H
