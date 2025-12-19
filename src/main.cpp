#include <iostream>
#include <chrono>

#include "game.hpp"

int main() {
    Game game(100, 100);

    game.init(50);  

    ThreadSafeCout() << "=== Starting simulation for 30 seconds ===";

    game.run(30); 

    auto& dungeon = game.getDungeon();
    auto survivors = dungeon.getAliveNPCs();

    ThreadSafeCout() << "\n=== Survivors (" << survivors.size() << ") ===";
    for (auto& npc : survivors) {
        auto pos = npc->getPosition();
        ThreadSafeCout() << npc->getType() << " " << npc->getName() << " (" 
                         << pos.getX() << "," << pos.getY() << ")";
    }

    return 0;
}