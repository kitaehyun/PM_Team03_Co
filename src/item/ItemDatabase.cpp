#include "item/ItemDatabase.h"

ItemDatabase::ItemDatabase()
    : items{
          {"fluorescent_radish_seed", "형광무씨앗", ItemType::Seed, 12, 0, 1, 10},
          {"ash_corn_seed", "잿빛옥수수씨앗", ItemType::Seed, 17, 0, 2, 10},
          {"glow_mushroom_seedling", "야광버섯모종", ItemType::Seed, 25, 0, 3, 10},
          {"dust_wheat_seed", "먼지밀씨앗", ItemType::Seed, 20, 0, 1, 10},
          {"sturdy_bean_seed", "튼튼콩씨앗", ItemType::Seed, 55, 0, 7, 10},
          {"brass_carrot_seedling", "황동당근모종", ItemType::Seed, 100, 0, 10, 10},
          {"indigo_berry_seedling", "쪽빛베리모종", ItemType::Seed, 250, 0, 13, 10},
          {"crystal_sugarcane_seed", "수정사탕수수씨앗", ItemType::Seed, 275, 0, 15, 10},
          {"aurora_orchid_seedling", "오로라난초모종", ItemType::Seed, 500, 0, 17, 10},
          {"fluorescent_radish", "형광무", ItemType::CropProduct, 0, 25, 1, 10},
          {"ash_corn", "잿빛옥수수", ItemType::CropProduct, 0, 35, 2, 10},
          {"glow_mushroom", "야광버섯", ItemType::CropProduct, 0, 50, 3, 10},
          {"dust_wheat", "먼지밀", ItemType::CropProduct, 0, 40, 1, 10},
          {"sturdy_bean", "튼튼콩", ItemType::CropProduct, 0, 110, 7, 10},
          {"brass_carrot", "황동당근", ItemType::CropProduct, 0, 200, 10, 10},
          {"indigo_berry", "쪽빛베리", ItemType::CropProduct, 0, 500, 13, 10},
          {"crystal_sugarcane", "수정사탕수수", ItemType::CropProduct, 0, 550, 15, 10},
          {"aurora_orchid", "오로라난초", ItemType::CropProduct, 0, 1000, 17, 10},
          {"withered_fluorescent_radish", "시든 형광무", ItemType::CropProduct, 0, 1, 1, 10},
          {"withered_ash_corn", "시든 잿빛옥수수", ItemType::CropProduct, 0, 1, 2, 10},
          {"withered_glow_mushroom", "시든 야광버섯", ItemType::CropProduct, 0, 1, 3, 10},
          {"withered_dust_wheat", "시든 먼지밀", ItemType::CropProduct, 0, 1, 1, 10},
          {"withered_sturdy_bean", "시든 튼튼콩", ItemType::CropProduct, 0, 1, 7, 10},
          {"withered_brass_carrot", "시든 황동당근", ItemType::CropProduct, 0, 1, 10, 10},
          {"withered_indigo_berry", "시든 쪽빛베리", ItemType::CropProduct, 0, 1, 13, 10},
          {"withered_crystal_sugarcane", "시든 수정사탕수수", ItemType::CropProduct, 0, 1, 15, 10},
          {"withered_aurora_orchid", "시든 오로라난초", ItemType::CropProduct, 0, 1, 17, 10},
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
