#include "dungeon.hpp"
#include "random.hpp"

Dungeon::Dungeon(int width, int height) 
    : mapWidth(width), mapHeight(height) {
}

Dungeon::~Dungeon() {
    stopSimulation();
}

void Dungeon::addNPC(const std::string& type, const std::string& name, int x, int y) {
    std::unique_lock lock(npcsMutex);
    auto npc = NPCFactory::create(type, name, x, y);
    if (npc) {
        npcs.push_back(npc);
    } else {
        ThreadSafeCout() << "Unknown NPC type: " << type;
    }
}

void Dungeon::spawnRandomNPCs(int count) {
    std::unique_lock lock(npcsMutex);
    
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> typeDist(0, 2);
    std::uniform_int_distribution<int> xDist(0, mapWidth - 1);
    std::uniform_int_distribution<int> yDist(0, mapHeight - 1);
    
    const std::string types[] = {"Dragon", "Elf", "Druid"};
    
    for (int i = 0; i < count; ++i) {
        std::string type = types[typeDist(rng)];
        std::string name = type + "_" + std::to_string(i);
        int x = xDist(rng);
        int y = yDist(rng);
        
        auto npc = NPCFactory::create(type, name, x, y);
        if (npc) {
            npcs.push_back(npc);
        }
    }
}

void Dungeon::addObserver(IObserver* observer) {
    battleVisitor.addObserver(observer);
}

void Dungeon::notifyObservers(const std::string& msg) {
    battleVisitor.notify(msg);
}

void Dungeon::movementLoop() {
    while (running) {
        {
            std::shared_lock lock(npcsMutex);
            
            for (auto& npc : npcs) {
                if (!npc->isAlive()) continue;

                npc->moveRandom(mapWidth, mapHeight);

                for (auto& other : npcs) {
                    if (!other->isAlive() || npc.get() == other.get()) continue;
                    
                    if (npc->isInRangeForAttack(*other)) {
                        // Создаем задачу для битвы
                        battleTasks.push([this, npc, other]() {
                            if (npc->isAlive() && other->isAlive()) {
                                npc->accept(battleVisitor, *other);
                            }
                        });
                    }
                }
            }
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); 
    }
}

void Dungeon::battleLoop() {
    while (running) {
        auto task = battleTasks.tryPop();
        if (task) {
            (*task)();
        } else {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
}

void Dungeon::startSimulation(int durationSeconds) {
    running = true;

    movementThread = std::thread(&Dungeon::movementLoop, this);
    battleThread = std::thread(&Dungeon::battleLoop, this);

    auto startTime = std::chrono::steady_clock::now();
    while (running) {
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - startTime).count();
        
        if (elapsed >= durationSeconds) {
            break;
        }
        
        printMap();
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    
    stopSimulation();
}

void Dungeon::stopSimulation() {
    running = false;
    
    if (movementThread.joinable()) {
        movementThread.join();
    }
    
    if (battleThread.joinable()) {
        battleThread.join();
    }

    battleTasks.executeAll();
}

void Dungeon::printMap() const {
    ThreadSafeCout ts;
    ts << "\n=== Map ===";
    
    std::shared_lock lock(npcsMutex);

    std::vector<std::vector<char>> map(mapHeight, std::vector<char>(mapWidth, '.'));
    
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            auto pos = npc->getPosition();
            char symbol = '?';
            
            if (npc->getType() == "Dragon") symbol = 'D';
            else if (npc->getType() == "Elf") symbol = 'E';
            else if (npc->getType() == "Druid") symbol = 'R';  
            
            if (pos.getX() >= 0 && pos.getX() < mapWidth && 
                pos.getY() >= 0 && pos.getY() < mapHeight) {
                map[pos.getY()][pos.getX()] = symbol;
            }
        }
    }

    for (int y = 0; y < mapHeight; ++y) {
        for (int x = 0; x < mapWidth; ++x) {
            ts << map[y][x];
        }
        ts << "\n";
    }

    int aliveCount = 0;
    for (const auto& npc : npcs) {
        if (npc->isAlive()) aliveCount++;
    }
    
    ts << "Alive NPCs: " << aliveCount << "/" << npcs.size();
}

void Dungeon::printAll() const {
    ThreadSafeCout ts;
    ts << "\n=== All NPCs ===";
    
    std::shared_lock lock(npcsMutex);
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            auto pos = npc->getPosition();
            ts << npc->getType() << " " << npc->getName() << " (" 
               << pos.getX() << ", " << pos.getY() << ") - ALIVE";
        }
    }
}

std::vector<std::shared_ptr<NPC>> Dungeon::getAliveNPCs() const {
    std::shared_lock lock(npcsMutex);
    std::vector<std::shared_ptr<NPC>> alive;
    
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            alive.push_back(npc);
        }
    }
    
    return alive;
}

void Dungeon::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) return;
    
    std::shared_lock lock(npcsMutex);
    
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            file << npc->getType() << " " << npc->getName() << " " 
                 << npc->getPosition().getX() << " " << npc->getPosition().getY() << "\n";
        }
    }
}

void Dungeon::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;
    
    std::unique_lock lock(npcsMutex);
    npcs.clear();
    
    std::string line;
    while (std::getline(file, line)) {
        auto npc = NPCFactory::fromString(line);
        if (npc) {
            npcs.push_back(npc);
        }
    }
}