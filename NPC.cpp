#include "NPC.h"
#include <iostream>

NPC::NPC(std::string name, std::vector<std::string> dialogueLines)
    : Character(name, 50, 0), dialogue(dialogueLines), currentDialogue(0) {
    std::cout << "NPC " << name << " is here" << std::endl;
}

int NPC::get_attack_power() const {
    return 0;
}

void NPC::display_status() const {
    std::cout << "NPC: " << name << " - Dialogue options: " << dialogue.size() << std::endl;
}

void NPC::speak() {
    if (!dialogue.empty()) {
        std::cout << "[" << name << "]: " << dialogue[currentDialogue] << std::endl;
        currentDialogue = (currentDialogue + 1) % dialogue.size();
    }
}

void NPC::add_dialogue(std::string line) {
    dialogue.push_back(line);
}