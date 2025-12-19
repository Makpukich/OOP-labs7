#include "battle_visitor.hpp"

#include "dragon.hpp"
#include "elf.hpp"
#include "druid.hpp"
#include "gtest/gtest.h"
#include "observer.hpp"
#include "point.hpp"
#include <functional>

class DummyObserver : public IObserver {
public:
    std::vector<std::string> messages;

    void onEvent(const std::string& msg) override {
        messages.push_back(msg);
    }
};

// Простой тестовый посетитель для детерминированного тестирования
class TestBattleVisitor : public Visitor {
private:
    int attackRoll;
    int defenseRoll;
    DummyObserver* observer;
    
public:
    TestBattleVisitor(int attack, int defense, DummyObserver* obs) 
        : attackRoll(attack), defenseRoll(defense), observer(obs) {}
    
    void visit(Dragon& attacker, NPC& defender) override {
        resolve(attacker, defender);
    }
    
    void visit(Elf& attacker, NPC& defender) override {
        resolve(attacker, defender);
    }
    
    void visit(Druid& attacker, NPC& defender) override {
        resolve(attacker, defender);
    }
    
private:
    void resolve(NPC& A, NPC& B) {
        bool aKills = A.canKill(B, attackRoll, defenseRoll);
        bool bKills = B.canKill(A, defenseRoll, attackRoll);
        
        if (aKills && bKills) {
            A.kill();
            B.kill();
            if (observer) {
                observer->onEvent(A.getName() + " and " + B.getName() + " killed each other");
            }
        } else if (aKills) {
            B.kill();
            if (observer) {
                observer->onEvent(A.getName() + " killed " + B.getName());
            }
        } else if (bKills) {
            A.kill();
            if (observer) {
                observer->onEvent(B.getName() + " killed " + A.getName());
            }
        }
    }
};

TEST(BattleVisitorTest, DragonKillsElfWhenAttackHigher) {
    Point pointDragon(0, 0);
    Point pointElf(10, 10);

    Dragon dragon("Smaug", pointDragon);
    Elf elf("Legolas", pointElf);

    DummyObserver observer;
    TestBattleVisitor visitor(5, 3, &observer); // Атака 5 > Защита 3

    dragon.accept(visitor, elf);

    ASSERT_EQ(observer.messages.size(), 1);
    EXPECT_EQ(observer.messages[0], "Smaug killed Legolas");
    EXPECT_FALSE(elf.isAlive());
    EXPECT_TRUE(dragon.isAlive());
}

TEST(BattleVisitorTest, ElfKillsDruidWhenAttackHigher) {
    Point pointElf(0, 0);
    Point pointDruid(10, 10);

    Elf elf("Legolas", pointElf);
    Druid druid("Merlin", pointDruid);

    DummyObserver observer;
    TestBattleVisitor visitor(6, 2, &observer); // Атака 6 > Защита 2

    elf.accept(visitor, druid);

    ASSERT_EQ(observer.messages.size(), 1);
    EXPECT_EQ(observer.messages[0], "Legolas killed Merlin");
    EXPECT_FALSE(druid.isAlive());
    EXPECT_TRUE(elf.isAlive());
}

TEST(BattleVisitorTest, DruidKillsDragonWhenAttackHigher) {
    Point pointDruid(0, 0);
    Point pointDragon(10, 10);

    Druid druid("Merlin", pointDruid);
    Dragon dragon("Smaug", pointDragon);

    DummyObserver observer;
    TestBattleVisitor visitor(4, 3, &observer); // Атака 4 > Защита 3

    druid.accept(visitor, dragon);

    ASSERT_EQ(observer.messages.size(), 1);
    EXPECT_EQ(observer.messages[0], "Merlin killed Smaug");
    EXPECT_FALSE(dragon.isAlive());
    EXPECT_TRUE(druid.isAlive());
}

TEST(BattleVisitorTest, NoKillWhenAttackLower) {
    Point pointDragon(0, 0);
    Point pointElf(10, 10);

    Dragon dragon("Smaug", pointDragon);
    Elf elf("Legolas", pointElf);

    DummyObserver observer;
    TestBattleVisitor visitor(2, 5, &observer); // Атака 2 < Защита 5

    dragon.accept(visitor, elf);

    EXPECT_TRUE(observer.messages.empty());
    EXPECT_TRUE(elf.isAlive());
    EXPECT_TRUE(dragon.isAlive());
}

TEST(BattleVisitorTest, NoKillWhenAttackEqualsDefense) {
    Point pointElf(0, 0);
    Point pointDruid(10, 10);

    Elf elf("Legolas", pointElf);
    Druid druid("Merlin", pointDruid);

    DummyObserver observer;
    TestBattleVisitor visitor(4, 4, &observer); 

    elf.accept(visitor, druid);

    EXPECT_TRUE(observer.messages.empty());
    EXPECT_TRUE(druid.isAlive());
    EXPECT_TRUE(elf.isAlive());
}

TEST(BattleVisitorTest, RealBattleVisitorWithRandomDice) {
    Point pointDragon(0, 0);
    Point pointElf(10, 10);

    Dragon dragon("Smaug", pointDragon);
    Elf elf("Legolas", pointElf);

    DummyObserver observer;
    BattleVisitor visitor;
    visitor.addObserver(&observer);

    dragon.accept(visitor, elf);

    SUCCEED();
}

TEST(BattleVisitorTest, AttackRangeRespected) {
    Point pointDragon(0, 0);
    Point pointElf(100, 100); 

    Dragon dragon("Smaug", pointDragon);
    Elf elf("Legolas", pointElf);

    EXPECT_FALSE(dragon.isInRangeForAttack(elf));

    SUCCEED();
}