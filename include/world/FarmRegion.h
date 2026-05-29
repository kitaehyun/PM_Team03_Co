#pragma once

#include "world/Region.h"
#include "entity/BuildingManager.h"

class FarmRegion : public Region {
public:
    FarmRegion(BuildingManager& bm);
    
    // 오버라이드: 농작 가능 체크에 타일 제한 추가
    bool plantCropAt(int x, int y, Crop* crop) override;
    bool harvestCropAt(int x, int y, Player& player) override;
    
    int getCurrentCropCount() const;
    int getMaxCropCount() const;
    
private:
    BuildingManager& buildingManager;
    
    std::vector<std::string> createFarmTiles();
};
