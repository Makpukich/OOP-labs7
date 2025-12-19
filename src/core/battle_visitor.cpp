#include "battle_visitor.hpp"

#include "dragon.hpp"
#include "elf.hpp"
#include "druid.hpp"
#include "observer.hpp"

void BattleVisitor::addObserver(IObserver* obs) {
    observers.push_back(obs);
}

void BattleVisitor::notify(const std::string& msg) {
    for (auto* o : observers) {
        o->onEvent(msg);
    }
}

BattleResult BattleVisitor::resolve(NPC& A, NPC& B) {
    BattleResult result;
    
    int attackRoll = roll_d6();
    int defenseRoll = roll_d6();
    
    bool aKills = A.canKill(B, attackRoll, defenseRoll);
    bool bKills = B.canKill(A, defenseRoll, attackRoll); 
    
    if (aKills && bKills) {
        result.dead1 = &A;
        result.dead2 = &B;
        A.kill();
        B.kill();
        notify(A.getName() + " and " + B.getName() + " killed each other (Attack: " + 
               std::to_string(attackRoll) + " vs Defense: " + std::to_string(defenseRoll) + ")");
    } else if (aKills) {
        result.dead2 = &B;
        B.kill();
        notify(A.getName() + " killed " + B.getName() + " (Attack: " + 
               std::to_string(attackRoll) + " > Defense: " + std::to_string(defenseRoll) + ")");
    } else if (bKills) {
        result.dead1 = &A;
        A.kill();
        notify(B.getName() + " killed " + A.getName() + " (Attack: " + 
               std::to_string(defenseRoll) + " > Defense: " + std::to_string(attackRoll) + ")");
    } else {
        // Никто не убивает
        notify(A.getName() + " and " + B.getName() + " fought but no one died (Attack: " + 
               std::to_string(attackRoll) + " vs Defense: " + std::to_string(defenseRoll) + ")");
    }
    
    return result;
}

void BattleVisitor::visit(Dragon& attacker, NPC& defender) {
    resolve(attacker, defender);
}

void BattleVisitor::visit(Elf& attacker, NPC& defender) {
    resolve(attacker, defender);
}

void BattleVisitor::visit(Druid& attacker, NPC& defender) {
    resolve(attacker, defender);
}