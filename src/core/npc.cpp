#include "npc.hpp"
#include <random>
#include <cmath>

NPC::NPC(std::string name, const Point& pos, int moveDist, int attackDist) 
    : name(std::move(name)), position(pos), moveDistance(moveDist), attackRange(attackDist) {
}

const std::string& NPC::getName() const {
    return name;
}

const Point& NPC::getPosition() const {
    return position;
}

Point& NPC::getPositionRef() {
    return position;
}

double NPC::distanceTo(const NPC& other) const {
    return position.distanceTo(other.position);
}

double NPC::distanceTo(const Point& point) const {
    return position.distanceTo(point);
}

bool NPC::isAlive() const {
    return alive.load();
}

void NPC::kill() {
    alive.store(false);
}

int NPC::getMoveDistance() const {
    return moveDistance.load();
}

int NPC::getAttackRange() const {
    return attackRange.load();
}

void NPC::moveRandom(int mapWidth, int mapHeight) {
    if (!alive) return;
    
    static thread_local std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> moveDir(-1, 1);
    
    int newX = position.getX() + moveDir(rng) * moveDistance;
    int newY = position.getY() + moveDir(rng) * moveDistance;
    
    // Проверяем границы карты
    if (newX < 0) newX = 0;
    if (newX >= mapWidth) newX = mapWidth - 1;
    if (newY < 0) newY = 0;
    if (newY >= mapHeight) newY = mapHeight - 1;
    
    position = Point(newX, newY);
}

bool NPC::isInRangeForAttack(const NPC& other) const {
    return distanceTo(other) <= attackRange;
}