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

Shop& GameState::getShop() {
    return shop;
}

const Shop& GameState::getShop() const {
    return shop;
}

TimeManager& GameState::getTimeManager() {
    return timeManager;
}

const TimeManager& GameState::getTimeManager() const {
    return timeManager;
}

void GameState::save(std::ostream& out) const {
    // Save file sections are plain text and loaded in this order.
    // Shop is fixed game data and is intentionally not saved.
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
            player.setPosition(8, 6);
        }
    }

    in >> section;
    if (section == "[MARKET]") {
        marketplace.load(in);
    }
}
