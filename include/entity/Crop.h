#pragma once

#include "entity/Entity.h"
#include "item/Item.h"

#include <string>

enum class CropGrade {
    S,
    A,
    B,
    C
};

struct CropType {
    std::string cropId;
    std::string seedItemId;
    std::string productItemId;
    std::string witheredItemId;
    std::string name;
    int unlockLevel;
    int maxPollution;
    int growthTime;
    int basePrice;
    int chanceS;
    int chanceA;
    int chanceB;
    int chanceC;
    std::string seedType; //씨앗 or 모종
    int harvestExp;  
};


class Crop : public Entity {
public:
    Crop();
    Crop(const CropType& type);

    void update() override;
    void interact(Player& player) override;

    void water();
    void wither();
    bool isHarvestable() const;
    bool isHarvested() const;
    bool isContaminated() const;
    bool isWithered() const;

    Item harvest();
    Item createHarvestItem() const;
    void markHarvested();
    void checkPollution(int currentPollution);

    int getGrowthTime() const;
    int getCurrentGrowth() const;
    int getBasePrice() const;
    int getUnlockLevel() const;
    int getMaxPollution() const;
    bool isWatered() const;
    int getDaysWithoutWater() const;
    const std::string& getTypeName() const;

    void save(std::ostream& out) const override;
    void load(std::istream& in) override;
    int getHarvestExp() const;


private:
    static int nextId;

    CropType cropType;
    int growthTime;
    int currentGrowth;
    int basePrice;
    bool watered;
    bool harvested;
    bool contaminated;
    int daysWithoutWater;   // 물 안 준 날 카운트 (4번 기능용으로 미리 추가)

    CropGrade rollGrade() const;
    int getGradePrice(CropGrade grade) const;
};
