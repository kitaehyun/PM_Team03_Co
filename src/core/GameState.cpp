#include "core/GameState.h"
#include "world/Region.h"
#include "world/World.h"

#include <algorithm>
#include <cstdlib>
#include <istream>
#include <ostream>
#include <string>

GameState::GameState() = default;

void GameState::update() {
    world.update();

    int currentDay = timeManager.getCurrentDay();
    Region& region = world.getCurrentRegion();

    // [TEST] 5의 배수 일차마다 오염도 10 상승. 추후 삭제 바람
    if (currentDay % 5 == 0) {
        int newPollution = std::min(200, region.getPollutionLevel() + 10);
        region.setPollutionLevel(newPollution);
    }

    // 랜덤 이벤트 (매일 각각 5% 확률)
    int droughtRoll = std::rand() % 100;
    int plagueRoll  = std::rand() % 100;

    if (droughtRoll < 5) {
        region.triggerDrought();
        lastEvent = "[가뭄] 극심한 가뭄이 발생했습니다! 밭의 작물이 모두 시들었습니다.";
    } else if (plagueRoll < 5) {
        buildingManager.getBarn().triggerPlague();
        lastEvent = "[전염병] 전염병이 퍼졌습니다! 축사의 가축이 모두 폐사했습니다.";
    } else {
        lastEvent = "";
    }
}

const std::string& GameState::getLastEvent() const {
    return lastEvent;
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

BuildingManager& GameState::getBuildingManager() { return buildingManager; }
const BuildingManager& GameState::getBuildingManager() const { return buildingManager; }

void GameState::save(std::ostream& out) const {
    save(out, nullptr);
}

void GameState::save(std::ostream& out, const Region* farmRegion) const {
    out << "[TIME]\n";
    timeManager.save(out);

    out << "[PLAYER]\n";
    player.save(out);

    out << "[WORLD]\n";
    world.save(out);

    out << "[MARKET]\n";
    marketplace.save(out);

    out << "[BUILDING]\n";
    buildingManager.save(out);

    if (farmRegion != nullptr) {
        out << "[FARM_REGION]\n";
        farmRegion->save(out);
    }
}


void GameState::load(std::istream& in) {
    load(in, nullptr);
}

void GameState::load(std::istream& in, Region* farmRegion) {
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
    }

    in >> section;
    if (section == "[MARKET]") {
        marketplace.load(in);
    }

    if (in >> section) {
        if (section == "[BUILDING]") {
            buildingManager.load(in);
        }
    }

    if (in >> section) {
        if (section == "[FARM_REGION]") {
            if (farmRegion != nullptr) {
                farmRegion->load(in);
            } else {
                Region skippedFarmRegion;
                skippedFarmRegion.load(in);
            }
        }
    }

    world.setCurrentRegionIndex(4);
    player.setPosition(8, 6);
}
