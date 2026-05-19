#pragma once

#include "entity/Entity.h"
#include "item/Item.h"

#include <string>

// 작물 등급
enum class CropGrade {
    S,  // x2.0
    A,  // x1.5
    B,  // x1.0
    C   // x0.6
};

// 작물 종류 데이터 (CropData.h에서 정의)
struct CropType {
    std::string name;
    int unlockLevel;       // 해금 레벨
    int maxPollution;      // 재배 가능 최대 오염도
    int growthTime;        // 성장 속도 (일)
    int shelfLife;         // 유통기한 (일)
    int basePrice;         // 판매 가격
    int chanceS;           // S등급 확률
    int chanceA;           // A등급 확률
    int chanceB;           // B등급 확률
    int chanceC;           // C등급 확률
};

class Crop : public Entity {
public:
    Crop();
    Crop(const CropType& type);

    void update() override;
    void interact(Player& player) override;

    void water();
    bool isHarvestable() const;
    bool isHarvested() const;
    bool isContaminated() const;  // 오염 상태
    bool isRotted() const;        // 유통기한 초과 여부 (인벤토리용)

    Item harvest();

    // 오염도 체크 (매일 업데이트 시 호출)
    void checkPollution(int currentPollution);

    int getGrowthTime() const;
    int getCurrentGrowth() const;
    int getBasePrice() const;
    int getUnlockLevel() const;
    int getMaxPollution() const;
    int getShelfLife() const;
    bool isWatered() const;
    CropGrade getGrade() const;
    const std::string& getTypeName() const;

    void save(std::ostream& out) const override;
    void load(std::istream& in) override;

private:
    static int nextId;

    CropType cropType;
    int growthTime;
    int currentGrowth;
    int basePrice;
    bool watered;
    bool harvested;
    bool contaminated;    // 오염 상태 (재배 불가)
    int shelfLife;        // 유통기한
    int daysAfterHarvest; // 수확 후 경과 일수

    CropGrade rollGrade() const;  // 등급 랜덤 결정
    int getGradePrice(CropGrade grade) const;  // 등급별 가격 계산
};
