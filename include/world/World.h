#pragma once

#include "world/Region.h"

#include <iosfwd>
#include <string>
#include <vector>

class Player;

enum class Direction {
    North,
    South,
    West,
    East
};

class World {
public:
    World();

    Region& getCurrentRegion();
    const Region& getCurrentRegion() const;
    std::string getCurrentRegionName() const;
    std::string getRegionName(int index) const;
    int getCurrentRegionIndex() const;
    void setCurrentRegionIndex(int index);

    int getAdjacentRegionIndex(Direction direction) const;
    bool canMoveRegion(Direction direction) const;
    bool moveRegion(Direction direction, Player& player);

    void update();

    void save(std::ostream& out) const;
    void load(std::istream& in);

private:
    void initializeRegions();

    std::vector<Region> regions;
    int currentRegionIndex;
};
