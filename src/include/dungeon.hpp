#pragma once

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <fstream>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
#include <random>
#include <shared_mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "battle_visitor.hpp"
#include "npc.hpp"
#include "npc_factory.hpp"
#include "observer.hpp"
#include "task_queue.hpp"
#include "thread_safe_cout.hpp"

class Dungeon {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    mutable std::shared_mutex npcsMutex;
    BattleVisitor battleVisitor;
    
    std::thread movementThread;
    std::thread battleThread;
    std::atomic<bool> running{false};
    
    TaskQueue battleTasks;
    std::atomic<int> mapWidth;
    std::atomic<int> mapHeight;
    
    void movementLoop();
    void battleLoop();
    
public:
    explicit Dungeon(int width = 100, int height = 100);
    ~Dungeon();
    
    void addNPC(const std::string& type, const std::string& name, int x, int y);
    void spawnRandomNPCs(int count);
    
    void addObserver(IObserver* observer);
    void notifyObservers(const std::string& msg);
    
    void printMap() const;
    void printAll() const;
    
    void startSimulation(int durationSeconds);
    void stopSimulation();
    
    std::vector<std::shared_ptr<NPC>> getAliveNPCs() const;
    
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};