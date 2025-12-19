#include "elf.hpp"

#include "dragon.hpp"
#include "druid.hpp"
#include "gtest/gtest.h"
#include "visitor.hpp"

class DummyVisitor : public Visitor {
public:
    bool visitedDragon = false;
    bool visitedElf = false;
    bool visitedDruid = false;

    void visit(Dragon& attacker, NPC& defender) override {
        visitedDragon = true;
    }
    void visit(Elf& attacker, NPC& defender) override {
        visitedElf = true;
    }
    void visit(Druid& attacker, NPC& defender) override {
        visitedDruid = true;
    }
};

TEST(ElfTest, ConstructorAndProperties) {
    Point point(15, 25);
    Elf elf("Legolas", point);
    
    EXPECT_EQ(elf.getName(), "Legolas");
    EXPECT_EQ(elf.getType(), "Elf");
    EXPECT_EQ(elf.getPosition().getX(), 15);
    EXPECT_EQ(elf.getPosition().getY(), 25);
    EXPECT_EQ(elf.getMoveDistance(), 10);
    EXPECT_EQ(elf.getAttackRange(), 50);
    EXPECT_TRUE(elf.isAlive());
}

TEST(ElfTest, KillsLogic) {
    Point point1(0, 0);
    Elf elf1("Legolas", point1);

    Point point2(1, 1);
    Druid druid1("Merlin", point2);
    Dragon dragon1("Smaug", point2);
    Elf elf2("Legolas2", point2);

    EXPECT_TRUE(elf1.kills(druid1));     
    EXPECT_FALSE(elf1.kills(dragon1));   
    EXPECT_FALSE(elf1.kills(elf2));      
}

TEST(ElfTest, CanKillLogicWithDice) {
    Point point1(0, 0);
    Elf elf("Legolas", point1);

    Point point2(1, 1);
    Druid druid("Merlin", point2);
    Dragon dragon("Smaug", point2);

    EXPECT_TRUE(elf.canKill(druid, 4, 2));   
    EXPECT_TRUE(elf.canKill(druid, 6, 5));  
    EXPECT_FALSE(elf.canKill(druid, 1, 6));  
    EXPECT_FALSE(elf.canKill(druid, 3, 3));   
    
    EXPECT_FALSE(elf.canKill(dragon, 6, 1));

    EXPECT_FALSE(elf.canKill(elf, 6, 1));
}

TEST(ElfTest, AcceptVisitor) {
    Point point1(0, 0);
    Elf elf1("Legolas", point1);

    Point point2(1, 1);
    Druid druid1("Merlin", point2);

    DummyVisitor visitor1;
    elf1.accept(visitor1, druid1);

    EXPECT_FALSE(visitor1.visitedDragon);
    EXPECT_TRUE(visitor1.visitedElf);
    EXPECT_FALSE(visitor1.visitedDruid);
}

TEST(ElfTest, MoveDistance) {
    Point point(50, 50);
    Elf elf("Legolas", point);
    
    EXPECT_EQ(elf.getMoveDistance(), 10);
    
    elf.moveRandom(100, 100);
    auto newPos = elf.getPosition();
    
    EXPECT_GE(newPos.getX(), 40);  
    EXPECT_LE(newPos.getX(), 60);  
    EXPECT_GE(newPos.getY(), 40);
    EXPECT_LE(newPos.getY(), 60);
}

TEST(ElfTest, IsInRangeForAttack) {
    Point point1(0, 0);
    Point point2(30, 40);  
    Point point3(40, 40);  
    
    Elf elf("Legolas", point1);
    Druid druidClose("Merlin1", point2);
    Druid druidFar("Merlin2", point3);
    
    EXPECT_TRUE(elf.isInRangeForAttack(druidClose));
    EXPECT_FALSE(elf.isInRangeForAttack(druidFar));
}

TEST(ElfTest, StayWithinBounds) {
    Point point(95, 95);  
    Elf elf("Legolas", point);
    
    for (int i = 0; i < 100; i++) {
        elf.moveRandom(100, 100);
        auto pos = elf.getPosition();
        
        EXPECT_GE(pos.getX(), 0);
        EXPECT_LT(pos.getX(), 100);
        EXPECT_GE(pos.getY(), 0);
        EXPECT_LT(pos.getY(), 100);
    }
}