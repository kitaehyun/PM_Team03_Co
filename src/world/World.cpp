#include "world/World.h"

#include "player/Player.h"

#include <istream>
#include <ostream>
#include <string>
#include <vector>

namespace {
constexpr int GridWidth = 3;
constexpr int GridHeight = 3;
constexpr int StartingRegionIndex = 4;

int getGridX(int regionIndex) {
    return regionIndex % GridWidth;
}

int getGridY(int regionIndex) {
    return regionIndex / GridWidth;
}

int getRegionIndex(int gridX, int gridY) {
    return gridY * GridWidth + gridX;
}

int getPreferredRegionIndexForName(const std::string& name) {
    if (name == "North_West_Ruins" || name == "North_West_Wastes" || name == "North_West_Field") {
        return 0;
    }
    if (name == "North_Field") {
        return 1;
    }
    if (name == "North_East_Clean_Field" || name == "North_East_Ruins" || name == "North_East_Field") {
        return 2;
    }
    if (name == "West_Polluted_Field" || name == "West_Field") {
        return 3;
    }
    if (name == "Starting_Farm") {
        return 4;
    }
    if (name == "East_Clear_Field" || name == "East_Field") {
        return 5;
    }
    if (name == "South_West_Wasteland" || name == "South_West_Marsh" || name == "South_West_Field") {
        return 6;
    }
    if (name == "South_Farm_Field" || name == "South_Field") {
        return 7;
    }
    if (name == "South_East_Industrial" || name == "South_East_Basin" || name == "South_East_Field") {
        return 8;
    }

    return -1;
}
}

World::World() : currentRegionIndex(StartingRegionIndex) {
    initializeRegions();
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

void World::setCurrentRegionIndex(int index) {
    if (index >= 0 && index < static_cast<int>(regions.size())) {
        currentRegionIndex = index;
    } else {
        currentRegionIndex = StartingRegionIndex;
    }
}

int World::getAdjacentRegionIndex(Direction direction) const {
    int gridX = getGridX(currentRegionIndex);
    int gridY = getGridY(currentRegionIndex);

    switch (direction) {
    case Direction::North:
        --gridY;
        break;
    case Direction::South:
        ++gridY;
        break;
    case Direction::West:
        --gridX;
        break;
    case Direction::East:
        ++gridX;
        break;
    }

    if (gridX < 0 || gridX >= GridWidth || gridY < 0 || gridY >= GridHeight) {
        return -1;
    }

    return getRegionIndex(gridX, gridY);
}

bool World::canMoveRegion(Direction direction) const {
    const int targetIndex = getAdjacentRegionIndex(direction);
    return targetIndex >= 0 && targetIndex < static_cast<int>(regions.size());
}

bool World::moveRegion(Direction direction, Player& player) {
    const int targetIndex = getAdjacentRegionIndex(direction);
    if (targetIndex < 0 || targetIndex >= static_cast<int>(regions.size())) {
        return false;
    }

    currentRegionIndex = targetIndex;

    switch (direction) {
    case Direction::North:
        player.setPosition(8, 11);
        break;
    case Direction::South:
        player.setPosition(8, 1);
        break;
    case Direction::West:
        player.setPosition(15, 6);
        break;
    case Direction::East:
        player.setPosition(1, 6);
        break;
    }

    return true;
}

void World::update() {
    for (Region& region : regions) {
        region.update();
    }
}

void World::save(std::ostream& out) const {
    // World format:
    // currentRegionIndex
    // regionCount
    // followed by regionCount Region::save() blocks in index order.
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

    if (loadedRegions.size() == 9) {
        regions = loadedRegions;
    } else {
        initializeRegions();
        for (const Region& region : loadedRegions) {
            const int targetIndex = getPreferredRegionIndexForName(region.getName());
            if (targetIndex >= 0 && targetIndex < static_cast<int>(regions.size())) {
                regions[static_cast<std::size_t>(targetIndex)] = region;
            }
        }
    }

    if (loadedCurrentRegionIndex >= 0 &&
        loadedCurrentRegionIndex < static_cast<int>(loadedRegions.size())) {
        const int preferredIndex =
            getPreferredRegionIndexForName(loadedRegions[static_cast<std::size_t>(loadedCurrentRegionIndex)].getName());
        currentRegionIndex = preferredIndex >= 0 ? preferredIndex : loadedCurrentRegionIndex;
    } else {
        currentRegionIndex = StartingRegionIndex;
    }

    if (currentRegionIndex < 0 ||
        currentRegionIndex >= static_cast<int>(regions.size())) {
        currentRegionIndex = StartingRegionIndex;
    }
}

void World::initializeRegions() {
    regions.clear();
    regions.emplace_back("North_West_Ruins", 0);
    regions.emplace_back("North_Field", 1);
    regions.emplace_back("North_East_Clean_Field", 2);
    regions.emplace_back("West_Polluted_Field", 3);
    regions.emplace_back("Starting_Farm", 4);
    regions.emplace_back("East_Clear_Field", 5);
    regions.emplace_back("South_West_Wasteland", 6);
    regions.emplace_back("South_Farm_Field", 7);
    regions.emplace_back("South_East_Industrial", 8);
    currentRegionIndex = StartingRegionIndex;
}
