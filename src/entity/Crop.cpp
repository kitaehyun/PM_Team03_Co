#include "entity/Crop.h"
#include "entity/CropData.h"
#include "item/ItemDatabase.h"
#include "player/Player.h"

#include <cstdlib>
#include <istream>
#include <ostream>
#include <string>

namespace {
std::string gradeLabel(CropGrade grade) {
    switch (grade) {
    case CropGrade::S: return "[S]";
    case CropGrade::A: return "[A]";
    case CropGrade::B: return "[B]";
    case CropGrade::C: return "[C]";
    }

    return "";
}

std::string gradeSuffix(CropGrade grade) {
    switch (grade) {
    case CropGrade::S: return "_s";
    case CropGrade::A: return "_a";
    case CropGrade::B: return "_b";
    case CropGrade::C: return "_c";
    }

    return "";
}
}

int Crop::nextId = 1;

Crop::Crop()
    : Entity(0, ""),
      growthTime(0), currentGrowth(0), basePrice(0),
      watered(false), harvested(false), contaminated(false),
      daysWithoutWater(0) {}

Crop::Crop(const CropType& type)
    : Entity(nextId++, type.name),
      cropType(type),
      growthTime(type.growthTime),
      currentGrowth(0),
      basePrice(type.basePrice),
      watered(false),
      harvested(false),
      contaminated(false),
      daysWithoutWater(0) {}

void Crop::update() {
    if (!harvested && !contaminated) {
        if (watered) {
            daysWithoutWater = 0;
            if (currentGrowth < growthTime) {
                ++currentGrowth;
            }
        } else {
            ++daysWithoutWater;
            // 3일째 물을 안 주면 시듦
            if (daysWithoutWater >= 3) {
                contaminated = true;
            }
        }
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
        Item item = harvest();
        player.getInventory().addItem(item);
        player.gainExp(getHarvestExp());
    }
}

void Crop::water() {
    if (!harvested && !contaminated) {
        watered = true;
    }
}

void Crop::wither() {
    if (!harvested) {
        contaminated = true;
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

bool Crop::isWithered() const {
    return contaminated;
}

Item Crop::harvest() {
    Item harvestedItem = createHarvestItem();
    if (harvestedItem.getQuantity() > 0) {
        markHarvested();
    }

    return harvestedItem;
}

Item Crop::createHarvestItem() const {
    const ItemDatabase itemDatabase;

    // 정상 수확
    if (isHarvestable()) {
        CropGrade grade = rollGrade();
        int finalPrice = getGradePrice(grade);
        const ItemData* itemData = itemDatabase.findItem(cropType.productItemId);
        const std::string displayName = gradeLabel(grade) + (itemData == nullptr ? name : itemData->name);
        const int maxStack = itemData == nullptr ? 10 : itemData->maxStack;
        return Item(cropType.productItemId + gradeSuffix(grade), displayName, 1, finalPrice, maxStack);
    }

    // 오염/시든 작물 수확
    if (contaminated && !harvested) {
        const ItemData* itemData = itemDatabase.findItem(cropType.witheredItemId);
        const std::string displayName = itemData == nullptr ? "[시든]" + name : itemData->name;
        const int maxStack = itemData == nullptr ? 10 : itemData->maxStack;
        return Item(cropType.witheredItemId, displayName, 1, 1, maxStack);
    }

    return Item();
}

void Crop::markHarvested() {
    harvested = true;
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
bool Crop::isWatered() const { return watered; }
int Crop::getDaysWithoutWater() const { return daysWithoutWater; }
const std::string& Crop::getTypeName() const { return cropType.name; }

void Crop::save(std::ostream& out) const {
    out << id << ' ' << name << ' '
        << growthTime << ' ' << currentGrowth << ' '
        << basePrice << ' ' << watered << ' ' << harvested << ' '
        << contaminated << ' ' << daysWithoutWater << '\n';
}

void Crop::load(std::istream& in) {
    in >> id >> name >> growthTime >> currentGrowth >> basePrice
       >> watered >> harvested >> contaminated >> daysWithoutWater;

    const CropType* ct = findCropType(name);
    if (ct != nullptr) {
        cropType = *ct;
    }

    if (id >= nextId) {
        nextId = id + 1;
    }
}

int Crop::getHarvestExp() const {
    return cropType.harvestExp;
}
