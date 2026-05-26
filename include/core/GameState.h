#pragma once

#include "core/TimeManager.h"
#include "market/Marketplace.h"
#include "player/Player.h"
#include "world/World.h"

#include <iosfwd>
#include <string>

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

    const std::string& getLastEvent() const;  // 추가

    void save(std::ostream& out) const;
    void load(std::istream& in);

private:
    Player player;
    World world;
    Marketplace marketplace;
    TimeManager timeManager;
    std::string lastEvent;  // 추가
};
