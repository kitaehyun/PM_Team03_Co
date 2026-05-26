#pragma once

#include "entity/Livestock.h"

#include <vector>

inline const std::vector<LivestockType>& getAllLivestockTypes() {
    static const std::vector<LivestockType> livestockTypes = {
        // name,     unlock, maxPoll, price, product,    productionTime
        {"먼지닭",       1,    100,   100,  "달걀",           2},
        {"버섯소",        3,     80,   300,  "우유",           3},
        {"구름양",        7,     60,   530,  "양털",           6},
        {"쇠염소",       10,     40,   830,  "염소젖",         4},
        {"황금닭",       13,     25,  1500,  "황금달걀",       3},
    };
    return livestockTypes;
}

inline const LivestockType* findLivestockType(const std::string& name) {
    for (const auto& lt : getAllLivestockTypes()) {
        if (lt.name == name) {
            return &lt;
        }
    }
    return nullptr;
}
