#pragma once

#include "core/TimeManager.h"
#include "market/Marketplace.h"
#include "player/Player.h"
#include "shop/Shop.h"
#include "world/World.h"
#include "entity/BuildingManager.h"

#include <iosfwd>
#include <string>

class Region;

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

    Shop& getShop();
    const Shop& getShop() const;

    TimeManager& getTimeManager();
    const TimeManager& getTimeManager() const;

    BuildingManager& getBuildingManager();
    const BuildingManager& getBuildingManager() const;
    const std::string& getLastEvent() const;

    void save(std::ostream& out) const;
    void load(std::istream& in);
    void save(std::ostream& out, const Region* farmRegion) const;
    void load(std::istream& in, Region* farmRegion);

private:
    Player player;
    World world;
    Marketplace marketplace;
    Shop shop;
    TimeManager timeManager;
    BuildingManager buildingManager;
    std::string lastEvent;
};
