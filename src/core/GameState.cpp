#include "core/GameState.h"

#include <istream>
#include <ostream>
#include <string>

GameState::GameState() = default;

void GameState::update() {
    world.update();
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

BuildingManager& GameState::getBuildingManager() { return buildingManager; }
const BuildingManager& GameState::getBuildingManager() const { return buildingManager; }

void GameState::save(std::ostream& out) const {
    out << "[TIME]\n"; timeManager.save(out);
    out << "[PLAYER]\n"; player.save(out);
    out << "[WORLD]\n"; world.save(out);
    out << "[MARKET]\n"; marketplace.save(out);
    
    out << "[BUILDING]\n"; // 💡 2. 세이브 세션 추가
    buildingManager.save(out);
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
