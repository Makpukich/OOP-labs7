#include "dragon.hpp"
#include "visitor.hpp"

Dragon::Dragon(const std::string& name, const Point& pos) 
    : NPC(name, pos, 50, 30) {  
}

std::string Dragon::getType() const {
    return "Dragon";
}

bool Dragon::kills(const NPC& other) const {
    return other.getType() == "Elf";
}

void Dragon::accept(Visitor& visitor, NPC& other) {
    visitor.visit(*this, other);
}

bool Dragon::canKill(const NPC& other, int attackRoll, int defenseRoll) const {
    return kills(other) && attackRoll > defenseRoll;
}