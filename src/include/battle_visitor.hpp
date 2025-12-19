#pragma once

#include <cmath>
#include <string>
#include <vector>

#include "visitor.hpp"
#include "random.hpp"

class IObserver;

struct BattleResult {
    NPC* dead1 = nullptr;
    NPC* dead2 = nullptr;
};

class BattleVisitor : public Visitor {
private:
    std::vector<IObserver*> observers;
    
public:
    BattleVisitor() = default;
    
    void addObserver(IObserver* obs);
    
    void visit(Dragon& attacker, NPC& defender) override;
    void visit(Elf& attacker, NPC& defender) override;
    void visit(Druid& attacker, NPC& defender) override;
    
    void notify(const std::string& msg); 
    
private:
    BattleResult resolve(NPC& attacker, NPC& defender);
};