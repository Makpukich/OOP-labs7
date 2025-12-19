#include "dragon.hpp"

#include "elf.hpp"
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

TEST(DragonTest, ConstructorAndProperties) {
    Point point(10, 20);
    Dragon dragon("Smaug", point);
    
    EXPECT_EQ(dragon.getName(), "Smaug");
    EXPECT_EQ(dragon.getType(), "Dragon");
    EXPECT_EQ(dragon.getPosition().getX(), 10);
    EXPECT_EQ(dragon.getPosition().getY(), 20);
    EXPECT_EQ(dragon.getMoveDistance(), 50);
    EXPECT_EQ(dragon.getAttackRange(), 30);
    EXPECT_TRUE(dragon.isAlive());
}

TEST(DragonTest, KillsLogic) {
    Point point1(0, 0);
    Dragon dragon1("Smaug", point1);

    Point point2(1, 1);
    Elf elf1("Legolas", point2);
    Druid druid1("Merlin", point2);
    Dragon dragon2("Smaug2", point2);

    EXPECT_TRUE(dragon1.kills(elf1));      
    EXPECT_FALSE(dragon1.kills(druid1));  
    EXPECT_FALSE(dragon1.kills(dragon2));  
}

TEST(DragonTest, CanKillLogicWithDice) {
    Point point1(0, 0);
    Dragon dragon("Smaug", point1);

    Point point2(1, 1);
    Elf elf("Legolas", point2);
    Druid druid("Merlin", point2);

    EXPECT_TRUE(dragon.canKill(elf, 5, 3));   
    EXPECT_TRUE(dragon.canKill(elf, 6, 1));    
    EXPECT_FALSE(dragon.canKill(elf, 2, 4));  
    EXPECT_FALSE(dragon.canKill(elf, 4, 4));   

    EXPECT_FALSE(dragon.canKill(druid, 6, 1));
    EXPECT_FALSE(dragon.canKill(druid, 5, 2));
    
    EXPECT_FALSE(dragon.canKill(dragon, 6, 1));
}

TEST(DragonTest, AcceptVisitor) {
    Point point1(0, 0);
    Dragon dragon1("Smaug", point1);

    Point point2(1, 1);
    Elf elf1("Legolas", point2);

    DummyVisitor visitor1;
    dragon1.accept(visitor1, elf1);

    EXPECT_TRUE(visitor1.visitedDragon);
    EXPECT_FALSE(visitor1.visitedElf);
    EXPECT_FALSE(visitor1.visitedDruid);
}

TEST(DragonTest, MoveDistance) {
    Point point(50, 50);
    Dragon dragon("Smaug", point);
    
    EXPECT_EQ(dragon.getMoveDistance(), 50);
    
    dragon.moveRandom(100, 100);
    auto newPos = dragon.getPosition();
    
    EXPECT_GE(newPos.getX(), 0);
    EXPECT_LE(newPos.getX(), 99);
    EXPECT_GE(newPos.getY(), 0);
    EXPECT_LE(newPos.getY(), 99);
}

TEST(DragonTest, IsInRangeForAttack) {
    Point point1(0, 0);
    Point point2(20, 20);  
    Point point3(40, 40);  
    
    Dragon dragon("Smaug", point1);
    Elf elfClose("Legolas1", point2);
    Elf elfFar("Legolas2", point3);
    
    EXPECT_TRUE(dragon.isInRangeForAttack(elfClose));
    EXPECT_FALSE(dragon.isInRangeForAttack(elfFar));
}

TEST(DragonTest, KillMethod) {
    Point point(10, 20);
    Dragon dragon("Smaug", point);
    
    EXPECT_TRUE(dragon.isAlive());
    dragon.kill();
    EXPECT_FALSE(dragon.isAlive());

    Point originalPos = dragon.getPosition();
    dragon.moveRandom(100, 100);
    EXPECT_EQ(dragon.getPosition().getX(), originalPos.getX());
    EXPECT_EQ(dragon.getPosition().getY(), originalPos.getY());
}