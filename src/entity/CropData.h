#pragma once

#include "entity/Crop.h"

#include <vector>

inline const std::vector<CropType>& getAllCropTypes() {
    static const std::vector<CropType> cropTypes = {
        // name,         unlock, maxPoll, growth, price,   S,  A,  B,  C,   seedType,  exp
        {"형광무",            1,     90,      3,    25,   5, 15, 55, 25, "씨앗",   1},
        {"잿빛옥수수",        2,     85,      5,    35,  10, 20, 50, 20, "씨앗",   1},
        {"야광버섯",          3,     75,      4,    50,  40,  5,  5, 50, "모종",   2},
        {"먼지밀",            1,     60,      3,    40,   5, 10, 70, 15, "씨앗",   2},
        {"튼튼콩",            7,     47,      7,   110,  15, 20, 60,  5, "씨앗",   3},
        {"황동당근",         10,     47,      9,   200,  40, 20, 10, 30, "모종",   3},
        {"쪽빛베리",         13,     47,     11,   500,  20, 35, 40,  5, "모종",   4},
        {"수정사탕수수",      15,     25,     13,   550,  20, 40, 35,  5, "씨앗",   5},
        {"오로라난초",        17,     10,     17,  1000,  35, 30, 30,  5, "모종",   5},
    };
    return cropTypes;
}

inline const CropType* findCropType(const std::string& name) {
    for (const auto& ct : getAllCropTypes()) {
        if (ct.name == name) {
            return &ct;
        }
    }
    return nullptr;
}

inline const CropType* findCropTypeBySeedName(const std::string& seedName) {
    for (const auto& ct : getAllCropTypes()) {
        if ((ct.name + ct.seedType) == seedName) {
            return &ct;
        }
    }
    return nullptr;
}
