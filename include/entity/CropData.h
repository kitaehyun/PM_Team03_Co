#pragma once

#include "entity/Crop.h"

#include <vector>

inline const std::vector<CropType>& getAllCropTypes() {
    static const std::vector<CropType> cropTypes = {
        // cropId, seedItemId, productItemId, witheredItemId,
        // name, unlock, maxPoll, growth, price, S, A, B, C, seedType, exp
        {"fluorescent_radish", "fluorescent_radish_seed", "fluorescent_radish", "withered_fluorescent_radish",
         "형광무", 1, 90, 3, 25, 5, 15, 55, 25, "씨앗", 4},
        {"ash_corn", "ash_corn_seed", "ash_corn", "withered_ash_corn",
         "잿빛옥수수", 2, 85, 5, 35, 10, 20, 50, 20, "씨앗", 6},
        {"glow_mushroom", "glow_mushroom_seedling", "glow_mushroom", "withered_glow_mushroom",
         "야광버섯", 3, 75, 4, 50, 40, 5, 5, 50, "모종", 7},
        {"dust_wheat", "dust_wheat_seed", "dust_wheat", "withered_dust_wheat",
         "먼지밀", 1, 60, 3, 40, 5, 10, 70, 15, "씨앗", 6},
        {"sturdy_bean", "sturdy_bean_seed", "sturdy_bean", "withered_sturdy_bean",
         "튼튼콩", 7, 47, 7, 110, 15, 20, 60, 5, "씨앗", 12},
        {"brass_carrot", "brass_carrot_seedling", "brass_carrot", "withered_brass_carrot",
         "황동당근", 10, 47, 9, 200, 40, 20, 10, 30, "모종", 18},
        {"indigo_berry", "indigo_berry_seedling", "indigo_berry", "withered_indigo_berry",
         "쪽빛베리", 13, 47, 11, 500, 20, 35, 40, 5, "모종", 25},
        {"crystal_sugarcane", "crystal_sugarcane_seed", "crystal_sugarcane", "withered_crystal_sugarcane",
         "수정사탕수수", 15, 25, 13, 550, 20, 40, 35, 5, "씨앗", 28},
        {"aurora_orchid", "aurora_orchid_seedling", "aurora_orchid", "withered_aurora_orchid",
         "오로라난초", 17, 10, 17, 1000, 35, 30, 30, 5, "모종", 40},
    };
    return cropTypes;
}

inline const CropType* findCropType(const std::string& name) {
    for (const auto& ct : getAllCropTypes()) {
        if (ct.name == name || ct.cropId == name) {
            return &ct;
        }
    }
    return nullptr;
}

inline const CropType* findCropTypeBySeedItemId(const std::string& seedItemId) {
    for (const auto& ct : getAllCropTypes()) {
        if (ct.seedItemId == seedItemId) {
            return &ct;
        }
    }
    return nullptr;
}

inline const CropType* findCropTypeByProductItemId(const std::string& productItemId) {
    for (const auto& ct : getAllCropTypes()) {
        if (ct.productItemId == productItemId) {
            return &ct;
        }
    }
    return nullptr;
}
