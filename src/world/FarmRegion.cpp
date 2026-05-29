#include "world/FarmRegion.h"
#include "entity/Crop.h"
#include <iostream>

FarmRegion::FarmRegion(BuildingManager& bm) 
    : Region("Greenhouse"), buildingManager(bm) {
    tiles = createFarmTiles();
}

std::vector<std::string> FarmRegion::createFarmTiles() {
    return {
        "WWWWWWWWWWWWWWWWW",
        "WFFFFFFFFFFFFFFEW",  // E = Exit portal, F = Farmland
        "WFFFFFFFFFFFFFFEW",
        "WFFFFFFFFFFFFFFEW",
        "WFFFFFFFFFFFFFFEW",
        "WFFFFFFFFFFFFFFEW",
        "WFFFFFFFFFFFFFFEW",
        "WFFFFFFFFFFFFFFEW",
        "WFFFFFFFFFFFFFFEW",
        "WFFFFFFFFFFFFFFEW",
        "WFFFFFFFFFFFFFFEW",
        "WFFFFFFFFFFFFFFEW",
        "WWWWWWWWWWWWWWWWW",
    };
}

bool FarmRegion::plantCropAt(int x, int y, Crop* crop) {
    // 농장 레벨에 따른 타일 제한 체크
    int maxTiles = buildingManager.getFarm().getMaxTiles();
    int currentCount = getCurrentCropCount();
    
    if (currentCount >= maxTiles) {
        std::cout << "Greenhouse is full! (" << currentCount << "/" << maxTiles << ")\n";
        std::cout << "Upgrade your greenhouse to plant more crops!\n";
        delete crop;
        return false;
    }
    
    // 기본 plantCropAt 호출
    return Region::plantCropAt(x, y, crop);
}

int FarmRegion::getCurrentCropCount() const {
    int count = 0;
    for (const auto& pair : crops) {
        if (pair.second != nullptr && !pair.second->isHarvested()) {
            count++;
        }
    }
    return count;
}

int FarmRegion::getMaxCropCount() const {
    return buildingManager.getFarm().getMaxTiles();
}
