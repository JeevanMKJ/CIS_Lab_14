#ifndef NPC_H
#define NPC_H

#include "Character.h"
#include <vector>

class NPC : public Character {
private:
    std::vector<std::string> dialogue;
    int currentDialogue;

public:
    // Constructor
    NPC(std::string name, std::vector<std::string> dialogueLines);

    // MUST! override pure virtual function, even if there is no fight
    virtual int get_attack_power() const override;
    virtual void display_status() const override;

    // NPC-specific methods
    void speak();
    void add_dialogue(std::string line);
};

#endif