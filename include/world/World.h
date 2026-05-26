#pragma once

#include "world/Region.h"

#include <iosfwd>
#include <string>
#include <vector>

class Player;

struct Portal {
    int fromRegion;
    int fromX;
    int fromY;

    int toRegion;
    int toX;
    int toY;

    std::string message;
};

class World {
public:
    World();

    Region& getCurrentRegion();
    const Region& getCurrentRegion() const;
    std::string getCurrentRegionName() const;
    std::string getRegionName(int index) const;
    int getCurrentRegionIndex() const;

    const Portal* findPortalAt(int x, int y) const;
    void moveThroughPortal(const Portal& portal, Player& player);

    void update();

    void save(std::ostream& out) const;
    void load(std::istream& in);

private:
    void initializeRegions();
    void initializePortals();

    std::vector<Region> regions;
    std::vector<Portal> portals;
    int currentRegionIndex;
};
