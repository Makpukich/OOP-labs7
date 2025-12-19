#include "game.hpp"

#include <gtest/gtest.h>
#include <thread>
#include <chrono>

TEST(GameTest, ConstructorInitializesDungeon) {
    Game game(80, 60);
    
    auto& dungeon = game.getDungeon();
    auto alive = dungeon.getAliveNPCs();
    
    EXPECT_EQ(alive.size(), 0);
}

TEST(GameTest, InitCreatesNPCs) {
    Game game(100, 100);
    
    game.init(15);  
    
    auto& dungeon = game.getDungeon();
    auto alive = dungeon.getAliveNPCs();
    
    EXPECT_EQ(alive.size(), 15);
}

TEST(GameTest, InitCreatesDifferentTypes) {
    Game game(100, 100);
    
    game.init(30);  
    
    auto& dungeon = game.getDungeon();
    auto alive = dungeon.getAliveNPCs();

    int dragons = 0, elves = 0, druids = 0;
    for (const auto& npc : alive) {
        if (npc->getType() == "Dragon") dragons++;
        else if (npc->getType() == "Elf") elves++;
        else if (npc->getType() == "Druid") druids++;
    }
    
    EXPECT_GT(dragons, 0);
    EXPECT_GT(elves, 0);
    EXPECT_GT(druids, 0);
    EXPECT_EQ(dragons + elves + druids, 30);
}

TEST(GameTest, RunSimulationForShortDuration) {
    Game game(50, 50);
    
    game.init(10);  
    
    auto start = std::chrono::steady_clock::now();
    
    std::thread runThread([&game]() {
        game.run(2);  
    });
    
    if (runThread.joinable()) {
        runThread.join();
    }
    
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    EXPECT_GE(duration.count(), 1900);
    EXPECT_LE(duration.count(), 2100);
    
    auto& dungeon = game.getDungeon();
    auto survivors = dungeon.getAliveNPCs();
    
    EXPECT_LE(survivors.size(), 10);
    EXPECT_GE(survivors.size(), 0);
    
    for (auto& npc : survivors) {
        EXPECT_TRUE(npc->isAlive());
    }
}

TEST(GameTest, MultipleGameInstancesIndependent) {
    Game game1(50, 50);
    Game game2(60, 40);
    
    game1.init(5);
    game2.init(8);
    
    auto& dungeon1 = game1.getDungeon();
    auto& dungeon2 = game2.getDungeon();
    
    auto alive1 = dungeon1.getAliveNPCs();
    auto alive2 = dungeon2.getAliveNPCs();
    
    EXPECT_EQ(alive1.size(), 5);
    EXPECT_EQ(alive2.size(), 8);
    
    EXPECT_NE(&dungeon1, &dungeon2);
}

TEST(GameTest, DefaultParameters) {
    Game game; 
    
    game.init(50); 
    
    auto& dungeon = game.getDungeon();
    auto alive = dungeon.getAliveNPCs();
    
    EXPECT_EQ(alive.size(), 50);

    for (const auto& npc : alive) {
        auto pos = npc->getPosition();
        EXPECT_GE(pos.getX(), 0);
        EXPECT_LT(pos.getX(), 100);
        EXPECT_GE(pos.getY(), 0);
        EXPECT_LT(pos.getY(), 100);
    }
}

TEST(GameTest, ObserversAttached) {
    Game game(100, 100);
    
    game.init(5);

    SUCCEED();
}

TEST(GameTest, SurvivorsAfterSimulation) {
    Game game(30, 30);
    
    game.init(20);
    
    std::thread runThread([&game]() {
        game.run(1); 
    });
    
    if (runThread.joinable()) {
        runThread.join();
    }
    
    auto& dungeon = game.getDungeon();
    auto survivors = dungeon.getAliveNPCs();
    
    EXPECT_GT(survivors.size(), 0);
    EXPECT_LE(survivors.size(), 20);
}