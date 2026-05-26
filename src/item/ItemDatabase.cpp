#include "item/ItemDatabase.h"

ItemDatabase::ItemDatabase()
    : items{
          {"potato_seed", "Potato Seed", ItemType::Seed, 10, 0, 1, 10},
          {"carrot_seed", "Carrot Seed", ItemType::Seed, 20, 0, 2, 10},
          {"potato", "Potato", ItemType::CropProduct, 0, 20, 1, 10},
          {"carrot", "Carrot", ItemType::CropProduct, 0, 35, 2, 10},
          {"purifier_core", "Purifier Core", ItemType::PurificationItem, 100, 40, 3, 10},
          {"wood_plank", "Wood Plank", ItemType::BuildingUpgradeItem, 30, 10, 1, 10},
          {"metal_part", "Metal Part", ItemType::BuildingUpgradeItem, 60, 25, 2, 10},
          {"baby_chicken", "Baby Chicken", ItemType::BabyAnimal, 120, 0, 3, 1},
      } {}

const ItemData* ItemDatabase::findItem(const std::string& id) const {
    for (const ItemData& item : items) {
        if (item.id == id) {
            return &item;
        }
    }

    return nullptr;
}

std::vector<ItemData> ItemDatabase::getItemsByType(ItemType type) const {
    std::vector<ItemData> matches;
    for (const ItemData& item : items) {
        if (item.type == type) {
            matches.push_back(item);
        }
    }

    return matches;
}

const std::vector<ItemData>& ItemDatabase::getAllItems() const {
    return items;
}
