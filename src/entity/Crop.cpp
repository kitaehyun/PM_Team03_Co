#include "entity/Crop.h"
#include "entity/CropData.h"
#include "player/Player.h"

#include <cstdlib>
#include <istream>
#include <ostream>

int Crop::nextId = 1;

Crop::Crop()
    : Entity(0, ""),
      growthTime(0), currentGrowth(0), basePrice(0),
      watered(false), harvested(false), contaminated(false),
      shelfLife(0), daysAfterHarvest(0) {}

Crop::Crop(const CropType& type)
    : Entity(nextId++, type.name),
      cropType(type),
      growthTime(type.growthTime),
      currentGrowth(0),
      basePrice(type.basePrice),
      watered(false),
      harvested(false),
      contaminated(false),
      shelfLife(type.shelfLife),
      daysAfterHarvest(0) {}

void Crop::update() {
    // 오염/수확 상태면 성장 안 함
    if (!harvested && !contaminated && watered && currentGrowth < growthTime) {
        ++currentGrowth;
    }

    // 수확된 작물은 유통기한 카운트
    if (harvested) {
        ++daysAfterHarvest;
    }

    watered = false;
}

void Crop::checkPollution(int currentPollution) {
    if (!harvested && currentPollution > cropType.maxPollution) {
        contaminated = true;
    }
}

void Crop::interact(Player& player) {
    if (isHarvestable()) {
        Item harvested = harvest();
        player.getInventory().addItem(harvested);
        player.gainExp(5);
    }
}

void Crop::water() {
    if (!harvested && !contaminated) {
        watered = true;
    }
}

bool Crop::isHarvestable() const {
    return !harvested && !contaminated && currentGrowth >= growthTime;
}

bool Crop::isHarvested() const {
    return harvested;
}

bool Crop::isContaminated() const {
    return contaminated;
}

bool Crop::isRotted() const {
    return harvested && daysAfterHarvest > shelfLife;
}

Item Crop::harvest() {
    if (!isHarvestable()) {
        return Item();
    }

    harvested = true;
    daysAfterHarvest = 0;

    CropGrade grade = rollGrade();
    int finalPrice = getGradePrice(grade);

    // 등급 접두사를 이름에 붙여서 아이템 구분
    std::string gradeName;
    switch (grade) {
        case CropGrade::S: gradeName = "[S]"; break;
        case CropGrade::A: gradeName = "[A]"; break;
        case CropGrade::B: gradeName = "[B]"; break;
        case CropGrade::C: gradeName = "[C]"; break;
    }

    return Item(gradeName + name, 1, finalPrice);
}

CropGrade Crop::rollGrade() const {
    int roll = std::rand() % 100;
    if (roll < cropType.chanceS) return CropGrade::S;
    roll -= cropType.chanceS;
    if (roll < cropType.chanceA) return CropGrade::A;
    roll -= cropType.chanceA;
    if (roll < cropType.chanceB) return CropGrade::B;
    return CropGrade::C;
}

int Crop::getGradePrice(CropGrade grade) const {
    switch (grade) {
        case CropGrade::S: return static_cast<int>(basePrice * 2.0);
        case CropGrade::A: return static_cast<int>(basePrice * 1.5);
        case CropGrade::B: return basePrice;
        case CropGrade::C: return static_cast<int>(basePrice * 0.6);
        default:           return basePrice;
    }
}

int Crop::getGrowthTime() const { return growthTime; }
int Crop::getCurrentGrowth() const { return currentGrowth; }
int Crop::getBasePrice() const { return basePrice; }
int Crop::getUnlockLevel() const { return cropType.unlockLevel; }
int Crop::getMaxPollution() const { return cropType.maxPollution; }
int Crop::getShelfLife() const { return shelfLife; }
bool Crop::isWatered() const { return watered; }
CropGrade Crop::getGrade() const { return rollGrade(); }
const std::string& Crop::getTypeName() const { return cropType.name; }

void Crop::save(std::ostream& out) const {
    out << id << ' ' << name << ' '
        << growthTime << ' ' << currentGrowth << ' '
        << basePrice << ' ' << watered << ' ' << harvested << ' '
        << contaminated << ' ' << shelfLife << ' ' << daysAfterHarvest << '\n';
}

void Crop::load(std::istream& in) {
    in >> id >> name >> growthTime >> currentGrowth >> basePrice
       >> watered >> harvested >> contaminated >> shelfLife >> daysAfterHarvest;

    // CropData에서 타입 복원
    const CropType* ct = findCropType(name);
    if (ct != nullptr) {
        cropType = *ct;
    }

    if (id >= nextId) {
        nextId = id + 1;
    }
}
