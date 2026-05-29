#include "world/FarmRegion.h"
#include "entity/Crop.h"
#include "player/Player.h"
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

bool FarmRegion::harvestCropAt(int x, int y, Player& player) {
    const std::string key = std::to_string(x) + "," + std::to_string(y);
    auto found = crops.find(key);
    if (found == crops.end() || found->second == nullptr) {
        return false;
    }

    Crop* crop = found->second;
    if (!crop->isHarvestable() && !crop->isContaminated()) {
        return false;
    }
    if (crop->isHarvested()) {
        return false;
    }

    Item harvestedItem = crop->createHarvestItem();
    if (harvestedItem.getQuantity() > 0) {
        harvestedItem.setQuantity(buildingManager.getFarm().getHarvestYield(1));
        if (!player.getInventory().canAddItem(harvestedItem)) {
            return false;
        }

        if (!player.getInventory().addItem(harvestedItem)) {
            return false;
        }
        if (!crop->isContaminated()) {
            player.gainExp(crop->getHarvestExp());
        }
    }

    crop->markHarvested();
    delete crop;
    crops.erase(found);
    return true;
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
