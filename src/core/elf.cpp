#include "elf.hpp"
#include "visitor.hpp"

Elf::Elf(const std::string& name, const Point& pos) 
    : NPC(name, pos, 10, 50) {  
}

std::string Elf::getType() const {
    return "Elf";
}

bool Elf::kills(const NPC& other) const {
    return other.getType() == "Druid";
}

void Elf::accept(Visitor& visitor, NPC& other) {
    visitor.visit(*this, other);
}

bool Elf::canKill(const NPC& other, int attackRoll, int defenseRoll) const {
    return kills(other) && attackRoll > defenseRoll;
}