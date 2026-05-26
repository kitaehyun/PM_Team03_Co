#pragma once

#include "world/Region.h"
#include "entity/BuildingManager.h"

class BarnRegion : public Region {
public:
    BarnRegion(BuildingManager& bm);
    
    // 축사 전용 기능
    void showAnimalMenu(Player& player, BuildingManager& buildingManager);
    
private:
    BuildingManager& buildingManager;
    
    std::vector<std::string> createBarnTiles();
};
