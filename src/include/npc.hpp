#pragma once

#include <string>
#include <memory>
#include <atomic>
#include "point.hpp"

class Visitor;

class NPC {
protected:
    std::string name;
    Point position;
    std::atomic<bool> alive{true};
    std::atomic<int> moveDistance{0};
    std::atomic<int> attackRange{0};
    
public:
    NPC(std::string name, const Point& pos, int moveDist, int attackDist);
    virtual ~NPC() = default;

    virtual std::string getType() const = 0;
    
    const std::string& getName() const;
    const Point& getPosition() const;
    Point& getPositionRef();
    
    double distanceTo(const NPC& other) const;
    double distanceTo(const Point& point) const;
    
    virtual bool kills(const NPC& other) const = 0;
    virtual void accept(Visitor& visitor, NPC& other) = 0;
    
    bool isAlive() const;
    void kill();
    
    int getMoveDistance() const;
    int getAttackRange() const;
    
    virtual bool canKill(const NPC& other, int attackRoll, int defenseRoll) const = 0;
    
    void moveRandom(int mapWidth, int mapHeight);
    bool isInRangeForAttack(const NPC& other) const;
};