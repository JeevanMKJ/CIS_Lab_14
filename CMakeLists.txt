cmake_minimum_required(VERSION 3.20)
project(RPG)

set(CMAKE_CXX_STANDARD 17)

add_executable(RPG
    rpg_main.cpp
    Character.cpp
    Player.cpp
    Enemy.cpp
    NPC.cpp
    Inventory.cpp
    Item.cpp
    Map.cpp
    Game.cpp
    Character.h
    Player.h
    Enemy.h
    NPC.h
    Inventory.h
    Item.h
    Map.h
    Game.h
)