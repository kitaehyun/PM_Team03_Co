#include "core/GameState.h"

#include <istream>
#include <ostream>
#include <string>

#include "world/Region.h"
#include "world/World.h"
#include <algorithm>

GameState::GameState() = default;

// void GameState::update() {
//     world.update();
// }
void GameState::update() {
    world.update();

    // [TEST] 5의 배수 일차마다 오염도 10 상승
    int currentDay = timeManager.getCurrentDay();
    if (currentDay % 5 == 0) {
        Region& region = world.getCurrentRegion();
        int newPollution = std::min(200, region.getPollutionLevel() + 10);
        region.setPollutionLevel(newPollution);
    }
}



Player& GameState::getPlayer() {
    return player;
}

const Player& GameState::getPlayer() const {
    return player;
}

World& GameState::getWorld() {
    return world;
}

const World& GameState::getWorld() const {
    return world;
}

Marketplace& GameState::getMarketplace() {
    return marketplace;
}

const Marketplace& GameState::getMarketplace() const {
    return marketplace;
}

TimeManager& GameState::getTimeManager() {
    return timeManager;
}

const TimeManager& GameState::getTimeManager() const {
    return timeManager;
}

void GameState::save(std::ostream& out) const {
    out << "[TIME]\n";
    timeManager.save(out);

    out << "[PLAYER]\n";
    player.save(out);

    out << "[WORLD]\n";
    world.save(out);

    out << "[MARKET]\n";
    marketplace.save(out);
}

void GameState::load(std::istream& in) {
    std::string section;

    in >> section;
    if (section == "[TIME]") {
        timeManager.load(in);
    }

    in >> section;
    if (section == "[PLAYER]") {
        player.load(in);
    }

    in >> section;
    if (section == "[WORLD]") {
        world.load(in);
        if (in && !world.getCurrentRegion().canMoveTo(player.getX(), player.getY())) {
            player.setPosition(6, 5);
        }
    }

    in >> section;
    if (section == "[MARKET]") {
        marketplace.load(in);
    }
}
