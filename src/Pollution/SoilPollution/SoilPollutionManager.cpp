#include "SoilPollutionManager.hpp"


SoilPollutionManager::SoilPollutionManager(): nextZoneID(0) {
}

void SoilPollutionManager::dailyUpdate() {
    for(auto& sp : soilPollutionSet) {
        sp.dailyUpdate();
    }
}

double SoilPollutionManager::meanSoilPollutionValue() const {
    double totalSum(0.0);
    int totalCount(0);

    for(auto& sp : soilPollutionSet) {
        totalSum += sp.getPollution().getPollutionValue();
        ++totalCount;
    }
    
    return (totalCount == 0.0) ? 0.0 : totalSum/totalCount;
}

SoilPollution* SoilPollutionManager::findByPosition(int x, int y) {
    for(auto& sp : soilPollutionSet) {
        if(sp.isContain(x, y)) return &sp;
    }

    return nullptr;
}

SoilPollution* SoilPollutionManager::findByID(int id) {
    for(auto& sp : soilPollutionSet) {
        if(sp.zoneID == id) return &sp;
    }

    return nullptr;
}

bool SoilPollutionManager::isOverlap(const SoilPollution& _sp) const {
    for(const auto& sp : soilPollutionSet) {
        if(sp.zone.intersects(_sp.zone)) return true;
    }
    return false;
}


int SoilPollutionManager::createNewSoilPollution(int x, int y, int _width, int _height, int _pollutionValue) {
    SoilPollution newSp(x, y, _width, _height, _pollutionValue);
    if(isOverlap(newSp)) {
        std::cout << "Soil Pollution Zone is ovelaped!\n";
        return -1;
    }
    newSp.zoneID = nextZoneID++;
    soilPollutionSet.push_back(newSp);
    return newSp.zoneID;
}


void SoilPollutionManager::setPollutionRate(int value) {
    for(auto& sp : soilPollutionSet) {
        sp.setPollutionRate(value);
    }
}