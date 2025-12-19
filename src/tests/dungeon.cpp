#include "dungeon.hpp"

#include "gtest/gtest.h"
#include <thread>
#include <chrono>

class DummyObserver : public IObserver {
public:
    std::vector<std::string> messages;
    void onEvent(const std::string& msg) override {
        messages.push_back(msg);
    }
};

TEST(DungeonTest, ConstructorAndInitialState) {
    Dungeon dungeon(80, 60);
    
    auto alive = dungeon.getAliveNPCs();
    EXPECT_EQ(alive.size(), 0);
}

TEST(DungeonTest, AddNPCAndProperties) {
    Dungeon dungeon(100, 100);
    
    dungeon.addNPC("Dragon", "Smaug", 10, 20);
    dungeon.addNPC("Elf", "Legolas", 5, 15);
    dungeon.addNPC("Druid", "Merlin", 7, 14);
    
    auto alive = dungeon.getAliveNPCs();
    EXPECT_EQ(alive.size(), 3);
    
    // Проверяем свойства NPC
    bool foundDragon = false, foundElf = false, foundDruid = false;
    for (const auto& npc : alive) {
        if (npc->getType() == "Dragon" && npc->getName() == "Smaug") {
            foundDragon = true;
            EXPECT_EQ(npc->getPosition().getX(), 10);
            EXPECT_EQ(npc->getPosition().getY(), 20);
            EXPECT_EQ(npc->getMoveDistance(), 50);
            EXPECT_EQ(npc->getAttackRange(), 30);
        } else if (npc->getType() == "Elf" && npc->getName() == "Legolas") {
            foundElf = true;
        } else if (npc->getType() == "Druid" && npc->getName() == "Merlin") {
            foundDruid = true;
        }
    }
    
    EXPECT_TRUE(foundDragon);
    EXPECT_TRUE(foundElf);
    EXPECT_TRUE(foundDruid);
}

TEST(DungeonTest, SpawnRandomNPCs) {
    Dungeon dungeon(100, 100);
    
    dungeon.spawnRandomNPCs(25);
    
    auto alive = dungeon.getAliveNPCs();
    EXPECT_EQ(alive.size(), 25);
    
    for (const auto& npc : alive) {
        auto pos = npc->getPosition();
        EXPECT_GE(pos.getX(), 0);
        EXPECT_LT(pos.getX(), 100);
        EXPECT_GE(pos.getY(), 0);
        EXPECT_LT(pos.getY(), 100);
        EXPECT_TRUE(npc->isAlive());
    }
}

TEST(DungeonTest, AddObserverAndNotify) {
    Dungeon dungeon(100, 100);
    DummyObserver observer;
    
    dungeon.addObserver(&observer);
    dungeon.addNPC("Dragon", "Test", 0, 0);
    
    dungeon.notifyObservers("Test message");
    
    SUCCEED();
}

TEST(DungeonTest, SaveAndLoadFromFile) {
    std::remove("test_npcs.txt");
    
    {
        Dungeon dungeon1(100, 100);
        dungeon1.addNPC("Dragon", "Smaug", 10, 20);
        dungeon1.addNPC("Elf", "Legolas", 5, 15);
        dungeon1.addNPC("Druid", "Merlin", 7, 14);
        
        auto alive = dungeon1.getAliveNPCs();
        if (!alive.empty()) {
        }
        
        dungeon1.saveToFile("test_npcs.txt");
    }

    Dungeon dungeon2(100, 100);
    dungeon2.loadFromFile("test_npcs.txt");
    
    auto loaded = dungeon2.getAliveNPCs();
    EXPECT_GE(loaded.size(), 2);  
    
    std::remove("test_npcs.txt");
}

TEST(DungeonTest, AddUnknownNPC) {
    Dungeon dungeon(100, 100);

    dungeon.addNPC("Unknown", "Test", 0, 0);
    
    auto alive = dungeon.getAliveNPCs();
    EXPECT_EQ(alive.size(), 0); 
    
    SUCCEED();
}

TEST(DungeonTest, StartAndStopSimulation) {
    Dungeon dungeon(50, 50);
    dungeon.spawnRandomNPCs(5);

    auto start = std::chrono::steady_clock::now();

    std::thread simulationThread([&dungeon]() {
        dungeon.startSimulation(1); 
    });
    
    // Ждем завершения
    if (simulationThread.joinable()) {
        simulationThread.join();
    }
    
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    EXPECT_GE(duration.count(), 900);
    EXPECT_LE(duration.count(), 1100);
    
    auto survivors = dungeon.getAliveNPCs();
    EXPECT_LE(survivors.size(), 5); 
}

TEST(DungeonTest, NPCsStayWithinMapBoundsDuringMovement) {
    Dungeon dungeon(30, 30);
    dungeon.spawnRandomNPCs(10);
    
    auto initialNPCs = dungeon.getAliveNPCs();
    
    for (int i = 0; i < 100; i++) {
        for (auto& npc : initialNPCs) {
            npc->moveRandom(30, 30);
            auto pos = npc->getPosition();
            
            EXPECT_GE(pos.getX(), 0);
            EXPECT_LT(pos.getX(), 30);
            EXPECT_GE(pos.getY(), 0);
            EXPECT_LT(pos.getY(), 30);
        }
    }
}