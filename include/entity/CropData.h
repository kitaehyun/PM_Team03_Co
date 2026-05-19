#pragma once

#include "entity/Crop.h"

#include <vector>

// 모든 작물 종류 데이터 정의
inline const std::vector<CropType>& getAllCropTypes() {
    static const std::vector<CropType> cropTypes = {
        // name,         unlock, maxPoll, growth, shelf, price,  S,  A,  B,  C
        {"형광무",            1,     90,      3,     4,    25,   5, 15, 55, 25},
        {"잿빛옥수수",        2,     85,      5,     7,    35,  10, 20, 50, 20},
        {"야광버섯",          3,     75,      4,     3,    50,  40,  5,  5, 50},
        {"먼지밀",            1,     60,      3,     5,    40,   5, 10, 70, 15},
        {"튼튼콩",            7,     47,      7,     8,   110,  15, 20, 60,  5},
        {"황동당근",         10,     47,      9,     9,   200,  40, 20, 10, 30},
        {"쪽빛베리",         13,     47,     11,     2,   500,  20, 35, 40,  5},
        {"수정사탕수수",      15,     25,     13,    14,   550,  20, 40, 35,  5},
        {"오로라난초",        17,     10,     17,    10,  1000,  35, 30, 30,  5},
    };
    return cropTypes;
}

// 이름으로 CropType 찾기
inline const CropType* findCropType(const std::string& name) {
    for (const auto& ct : getAllCropTypes()) {
        if (ct.name == name) {
            return &ct;
        }
    }
    return nullptr;
}
