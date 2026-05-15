#include "world/World.h"

#include "player/Player.h"

#include <istream>
#include <ostream>

World::World() : currentRegionIndex(0) {
    initializeRegions();
    initializePortals();
}

Region& World::getCurrentRegion() {
    return regions.at(static_cast<std::size_t>(currentRegionIndex));
}

const Region& World::getCurrentRegion() const {
    return regions.at(static_cast<std::size_t>(currentRegionIndex));
}

std::string World::getCurrentRegionName() const {
    return getCurrentRegion().getName();
}

std::string World::getRegionName(int index) const {
    if (index < 0 || index >= static_cast<int>(regions.size())) {
        return "Unknown_Region";
    }

    return regions[static_cast<std::size_t>(index)].getName();
}

int World::getCurrentRegionIndex() const {
    return currentRegionIndex;
}

const Portal* World::findPortalAt(int x, int y) const {
    for (const Portal& portal : portals) {
        if (portal.fromRegion == currentRegionIndex &&
            portal.fromX == x &&
            portal.fromY == y) {
            return &portal;
        }
    }

    return nullptr;
}

void World::moveThroughPortal(const Portal& portal, Player& player) {
    if (portal.toRegion < 0 || portal.toRegion >= static_cast<int>(regions.size())) {
        return;
    }

    currentRegionIndex = portal.toRegion;
    player.setPosition(portal.toX, portal.toY);
}

void World::update() {
    for (Region& region : regions) {
        region.update();
    }
}

void World::save(std::ostream& out) const {
    out << currentRegionIndex << '\n';
    out << regions.size() << '\n';
    for (const Region& region : regions) {
        region.save(out);
    }
}

void World::load(std::istream& in) {
    int loadedCurrentRegionIndex = 0;
    std::size_t regionCount = 0;

    in >> loadedCurrentRegionIndex;
    in >> regionCount;

    if (!in || regionCount == 0) {
        in.setstate(std::ios::failbit);
        return;
    }

    std::vector<Region> loadedRegions;
    loadedRegions.reserve(regionCount);

    for (std::size_t i = 0; i < regionCount; ++i) {
        Region region;
        region.load(in);
        if (!in) {
            return;
        }

        loadedRegions.push_back(region);
    }

    regions = loadedRegions;
    if (regions.size() < 5) {
        const std::vector<std::string> defaultNames = {
            "Starting_Farm",
            "North_West_Field",
            "North_East_Field",
            "South_West_Field",
            "South_East_Field",
        };

        for (std::size_t i = regions.size(); i < defaultNames.size(); ++i) {
            regions.emplace_back(defaultNames[i]);
        }
    }

    currentRegionIndex = loadedCurrentRegionIndex;
    if (currentRegionIndex < 0 ||
        currentRegionIndex >= static_cast<int>(regions.size())) {
        currentRegionIndex = 0;
    }
}

void World::initializeRegions() {
    regions.clear();
    regions.emplace_back("Starting_Farm");
    regions.emplace_back("North_West_Field");
    regions.emplace_back("North_East_Field");
    regions.emplace_back("South_West_Field");
    regions.emplace_back("South_East_Field");
    currentRegionIndex = 0;
}

void World::initializePortals() {
    portals = {
        {0, 0, 0, 1, 14, 10, "North_West_Field"},
        {0, 15, 0, 2, 1, 10, "North_East_Field"},
        {0, 0, 11, 3, 14, 1, "South_West_Field"},
        {0, 15, 11, 4, 1, 1, "South_East_Field"},
        {1, 15, 11, 0, 1, 1, "Starting_Farm"},
        {2, 0, 11, 0, 14, 1, "Starting_Farm"},
        {3, 15, 0, 0, 1, 10, "Starting_Farm"},
        {4, 0, 0, 0, 14, 10, "Starting_Farm"},
    };
}
