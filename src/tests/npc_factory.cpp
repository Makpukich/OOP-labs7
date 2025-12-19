#include "npc_factory.hpp"

#include "dragon.hpp"
#include "elf.hpp"
#include "druid.hpp"
#include "gtest/gtest.h"
#include <sstream>

TEST(NPCFactoryTest, CreateDragon) {
    std::shared_ptr<NPC> dragon = NPCFactory::create("Dragon", "Smaug", 10, 20);
    ASSERT_NE(dragon, nullptr);
    EXPECT_EQ(dragon->getType(), "Dragon");
    EXPECT_EQ(dragon->getName(), "Smaug");
    EXPECT_EQ(dragon->getPosition().getX(), 10);
    EXPECT_EQ(dragon->getPosition().getY(), 20);
    EXPECT_EQ(dragon->getMoveDistance(), 50);
    EXPECT_EQ(dragon->getAttackRange(), 30);
    EXPECT_TRUE(dragon->isAlive());
}

TEST(NPCFactoryTest, CreateElf) {
    std::shared_ptr<NPC> elf = NPCFactory::create("Elf", "Legolas", 5, 15);
    ASSERT_NE(elf, nullptr);
    EXPECT_EQ(elf->getType(), "Elf");
    EXPECT_EQ(elf->getName(), "Legolas");
    EXPECT_EQ(elf->getPosition().getX(), 5);
    EXPECT_EQ(elf->getPosition().getY(), 15);
    EXPECT_EQ(elf->getMoveDistance(), 10);
    EXPECT_EQ(elf->getAttackRange(), 50);
    EXPECT_TRUE(elf->isAlive());
}

TEST(NPCFactoryTest, CreateDruid) {
    std::shared_ptr<NPC> druid = NPCFactory::create("Druid", "Merlin", 7, 14);
    ASSERT_NE(druid, nullptr);
    EXPECT_EQ(druid->getType(), "Druid");
    EXPECT_EQ(druid->getName(), "Merlin");
    EXPECT_EQ(druid->getPosition().getX(), 7);
    EXPECT_EQ(druid->getPosition().getY(), 14);
    EXPECT_EQ(druid->getMoveDistance(), 10);
    EXPECT_EQ(druid->getAttackRange(), 10);
    EXPECT_TRUE(druid->isAlive());
}

TEST(NPCFactoryTest, CreateUnknownType) {
    std::shared_ptr<NPC> unknown = NPCFactory::create("Bear", "Baloo", 0, 0);
    EXPECT_EQ(unknown, nullptr);
    
    std::shared_ptr<NPC> empty = NPCFactory::create("", "Test", 0, 0);
    EXPECT_EQ(empty, nullptr);
}

TEST(NPCFactoryTest, FromStringCreatesDragon) {
    std::shared_ptr<NPC> dragonFromString = NPCFactory::fromString("Dragon Smaug 10 20");
    ASSERT_NE(dragonFromString, nullptr);
    EXPECT_EQ(dragonFromString->getType(), "Dragon");
    EXPECT_EQ(dragonFromString->getName(), "Smaug");
    EXPECT_EQ(dragonFromString->getPosition().getX(), 10);
    EXPECT_EQ(dragonFromString->getPosition().getY(), 20);
}

TEST(NPCFactoryTest, FromStringCreatesElf) {
    std::shared_ptr<NPC> elfFromString = NPCFactory::fromString("Elf Legolas 5 15");
    ASSERT_NE(elfFromString, nullptr);
    EXPECT_EQ(elfFromString->getType(), "Elf");
    EXPECT_EQ(elfFromString->getName(), "Legolas");
    EXPECT_EQ(elfFromString->getPosition().getX(), 5);
    EXPECT_EQ(elfFromString->getPosition().getY(), 15);
}

TEST(NPCFactoryTest, FromStringCreatesDruid) {
    std::shared_ptr<NPC> druidFromString = NPCFactory::fromString("Druid Merlin 7 14");
    ASSERT_NE(druidFromString, nullptr);
    EXPECT_EQ(druidFromString->getType(), "Druid");
    EXPECT_EQ(druidFromString->getName(), "Merlin");
    EXPECT_EQ(druidFromString->getPosition().getX(), 7);
    EXPECT_EQ(druidFromString->getPosition().getY(), 14);
}

TEST(NPCFactoryTest, FromStringInvalidFormat) {
    std::shared_ptr<NPC> invalid1 = NPCFactory::fromString("Dragon Smaug 10");
    EXPECT_EQ(invalid1, nullptr);
    
    std::shared_ptr<NPC> invalid2 = NPCFactory::fromString("Dragon Smaug abc def");
    EXPECT_EQ(invalid2, nullptr);
    
    std::shared_ptr<NPC> invalid3 = NPCFactory::fromString("");
    EXPECT_EQ(invalid3, nullptr);
    
    std::shared_ptr<NPC> invalid4 = NPCFactory::fromString("   ");
    EXPECT_EQ(invalid4, nullptr);
    
    std::shared_ptr<NPC> invalid5 = NPCFactory::fromString("Bear Baloo 0 0");
    EXPECT_EQ(invalid5, nullptr);
}

TEST(NPCFactoryTest, FromStringWithExtraSpaces) {
    std::shared_ptr<NPC> npc1 = NPCFactory::fromString("  Dragon  Smaug  10  20  ");
    ASSERT_NE(npc1, nullptr);
    EXPECT_EQ(npc1->getType(), "Dragon");
    EXPECT_EQ(npc1->getName(), "Smaug");
    EXPECT_EQ(npc1->getPosition().getX(), 10);
    EXPECT_EQ(npc1->getPosition().getY(), 20);
    
    std::shared_ptr<NPC> npc2 = NPCFactory::fromString("Elf\tLegolas\t5\t15");
    ASSERT_NE(npc2, nullptr);
    EXPECT_EQ(npc2->getType(), "Elf");
    EXPECT_EQ(npc2->getName(), "Legolas");
    EXPECT_EQ(npc2->getPosition().getX(), 5);
    EXPECT_EQ(npc2->getPosition().getY(), 15);
}

TEST(NPCFactoryTest, MultipleCreations) {
    auto dragon = NPCFactory::create("Dragon", "D1", 0, 0);
    auto elf = NPCFactory::create("Elf", "E1", 1, 1);
    auto druid = NPCFactory::create("Druid", "R1", 2, 2);
    
    ASSERT_NE(dragon, nullptr);
    ASSERT_NE(elf, nullptr);
    ASSERT_NE(druid, nullptr);
    
    EXPECT_EQ(dragon->getType(), "Dragon");
    EXPECT_EQ(elf->getType(), "Elf");
    EXPECT_EQ(druid->getType(), "Druid");

    EXPECT_NE(dragon.get(), elf.get());
    EXPECT_NE(elf.get(), druid.get());
    EXPECT_NE(druid.get(), dragon.get());
}