#include "entity/Crop.h"

#include "item/ItemDatabase.h"
#include "player/Player.h"

#include <istream>
#include <ostream>
#include <string>

namespace {
constexpr int DefaultCropHarvestExp = 2;

std::string getCropProductId(const std::string& cropName) {
    if (cropName == "Potato") {
        return "potato";
    }
    if (cropName == "Carrot") {
        return "carrot";
    }

    return "";
}
}

int Crop::nextId = 1;

Crop::Crop()
    : Entity(0, ""), growthTime(0), currentGrowth(0), basePrice(0),
      watered(false), harvested(false) {}

Crop::Crop(const std::string& name, int growthTime, int basePrice)
    : Entity(nextId++, name), growthTime(growthTime), currentGrowth(0),
      basePrice(basePrice), watered(false), harvested(false) {}

void Crop::update() {
    if (!harvested && watered && currentGrowth < growthTime) {
        ++currentGrowth;
    }

    watered = false;
}

void Crop::interact(Player& player) {
    if (isHarvestable()) {
        player.getInventory().addItem(harvest());
        player.gainExp(DefaultCropHarvestExp);
    }
}

void Crop::water() {
    if (!harvested) {
        watered = true;
    }
}

bool Crop::isHarvestable() const {
    return !harvested && currentGrowth >= growthTime;
}

bool Crop::isHarvested() const {
    return harvested;
}

Item Crop::harvest() {
    if (!isHarvestable()) {
        return Item();
    }

    harvested = true;

    const ItemDatabase itemDatabase;
    const ItemData* itemData = itemDatabase.findItem(getCropProductId(name));
    if (itemData != nullptr) {
        return Item(itemData->id, itemData->name, 1, itemData->baseSellPrice, itemData->maxStack);
    }

    return Item(name, 1, basePrice);
}

int Crop::getGrowthTime() const {
    return growthTime;
}

int Crop::getCurrentGrowth() const {
    return currentGrowth;
}

int Crop::getBasePrice() const {
    return basePrice;
}

bool Crop::isWatered() const {
    return watered;
}

void Crop::save(std::ostream& out) const {
    out << id << ' ' << name << ' ' << growthTime << ' ' << currentGrowth << ' '
        << basePrice << ' ' << watered << ' ' << harvested << '\n';
}

void Crop::load(std::istream& in) {
    in >> id >> name >> growthTime >> currentGrowth >> basePrice >> watered >> harvested;
    if (id >= nextId) {
        nextId = id + 1;
    }
}
