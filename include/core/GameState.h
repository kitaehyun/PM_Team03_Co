#pragma once

#include "core/TimeManager.h"
#include "market/Marketplace.h"
#include "player/Player.h"
#include "world/World.h"
#include "building/BuildingManager.h"

#include <iosfwd>

class GameState {
public:
    GameState();

    void update();

    Player& getPlayer();
    const Player& getPlayer() const;

    World& getWorld();
    const World& getWorld() const;

    Marketplace& getMarketplace();
    const Marketplace& getMarketplace() const;

    TimeManager& getTimeManager();
    const TimeManager& getTimeManager() const;

    BuildingManager& getBuildingManager();
    const BuildingManager& getBuildingManager() const;

    void save(std::ostream& out) const;
    void load(std::istream& in);

private:
    Player player;
    World world;
    Marketplace marketplace;
    TimeManager timeManager;
    BuildingManager buildingManager;
};
