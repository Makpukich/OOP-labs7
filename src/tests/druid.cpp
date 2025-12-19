#include "druid.hpp"

#include "dragon.hpp"
#include "elf.hpp"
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

TEST(DruidTest, ConstructorAndProperties) {
    Point point(5, 30);
    Druid druid("Merlin", point);
    
    EXPECT_EQ(druid.getName(), "Merlin");
    EXPECT_EQ(druid.getType(), "Druid");
    EXPECT_EQ(druid.getPosition().getX(), 5);
    EXPECT_EQ(druid.getPosition().getY(), 30);
    EXPECT_EQ(druid.getMoveDistance(), 10);
    EXPECT_EQ(druid.getAttackRange(), 10);
    EXPECT_TRUE(druid.isAlive());
}

TEST(DruidTest, KillsLogic) {
    Point point1(0, 0);
    Druid druid1("Merlin", point1);

    Point point2(1, 1);
    Dragon dragon1("Smaug", point2);
    Elf elf1("Legolas", point2);
    Druid druid2("Merlin2", point2);

    EXPECT_TRUE(druid1.kills(dragon1));   
    EXPECT_FALSE(druid1.kills(elf1));   
    EXPECT_FALSE(druid1.kills(druid2));   
}

TEST(DruidTest, CanKillLogicWithDice) {
    Point point1(0, 0);
    Druid druid("Merlin", point1);

    Point point2(1, 1);
    Dragon dragon("Smaug", point2);
    Elf elf("Legolas", point2);

    EXPECT_TRUE(druid.canKill(dragon, 3, 2));    
    EXPECT_TRUE(druid.canKill(dragon, 6, 1));    
    EXPECT_FALSE(druid.canKill(dragon, 2, 6));  
    EXPECT_FALSE(druid.canKill(dragon, 4, 4)); 

    EXPECT_FALSE(druid.canKill(elf, 6, 1));
    
    EXPECT_FALSE(druid.canKill(druid, 6, 1));
}

TEST(DruidTest, AcceptVisitor) {
    Point point1(0, 0);
    Druid druid1("Merlin", point1);

    Point point2(1, 1);
    Dragon dragon1("Smaug", point2);

    DummyVisitor visitor1;
    druid1.accept(visitor1, dragon1);

    EXPECT_FALSE(visitor1.visitedDragon);
    EXPECT_FALSE(visitor1.visitedElf);
    EXPECT_TRUE(visitor1.visitedDruid);
}

TEST(DruidTest, MoveDistance) {
    Point point(50, 50);
    Druid druid("Merlin", point);
    
    EXPECT_EQ(druid.getMoveDistance(), 10);
    
    druid.moveRandom(100, 100);
    auto newPos = druid.getPosition();
    
    EXPECT_GE(newPos.getX(), 40);
    EXPECT_LE(newPos.getX(), 60);
    EXPECT_GE(newPos.getY(), 40);
    EXPECT_LE(newPos.getY(), 60);
}

TEST(DruidTest, IsInRangeForAttack) {
    Point point1(0, 0);
    Point point2(5, 5);   
    Point point3(10, 10);  
    
    Druid druid("Merlin", point1);
    Dragon dragonClose("Smaug1", point2);
    Dragon dragonFar("Smaug2", point3);
    
    EXPECT_TRUE(druid.isInRangeForAttack(dragonClose));
    EXPECT_FALSE(druid.isInRangeForAttack(dragonFar));
}

TEST(DruidTest, SmallAttackRange) {
    Point point(0, 0);
    Druid druid("Merlin", point);
    
    EXPECT_EQ(druid.getAttackRange(), 10);  

    Point pointNear(7, 7);     
    Point pointFar(8, 8);      
    
    Dragon dragonNear("Smaug1", pointNear);
    Dragon dragonFar("Smaug2", pointFar);
    
    EXPECT_TRUE(druid.isInRangeForAttack(dragonNear));
    EXPECT_FALSE(druid.isInRangeForAttack(dragonFar));
}