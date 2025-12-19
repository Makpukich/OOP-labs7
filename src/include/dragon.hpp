#pragma once

#include <string>
#include "npc.hpp"

class Dragon : public NPC {
public:
    Dragon(const std::string& name, const Point& pos);
    std::string getType() const override;
    bool kills(const NPC& other) const override;
    void accept(Visitor& visitor, NPC& other) override;
    bool canKill(const NPC& other, int attackRoll, int defenseRoll) const override;
};