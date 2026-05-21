#include "SoilPollutionManager.hpp"


SoilPollutionManager::SoilPollutionManager(): nextZoneID(0) {
}

void SoilPollutionManager::SoilPollutionUpdate() {
    for(auto& sp : SoilPollutionSet) {
        sp.dailyUpdate();
    }
}

double SoilPollutionManager::meanSoilPollutionValue() const {
    double totalSum(0.0);
    int totalCount(0);

    for(auto& sp : SoilPollutionSet) {
        totalSum += sp.getPollution().getPollutionValue();
        ++totalCount;
    }
    
    return (totalCount == 0.0) ? 0.0 : totalSum/totalCount;
}

SoilPollution* SoilPollutionManager::findByPosition(int x, int y) {
    for(auto& sp : SoilPollutionSet) {
        if(sp.isContain(x, y)) return &sp;
    }

    return nullptr;
}

const SoilPollution* SoilPollutionManager::findByPosition(int x, int y) const {
    for(auto& sp : SoilPollutionSet) {
        if(sp.isContain(x, y)) return &sp;
    }

    return nullptr;
}

SoilPollution* SoilPollutionManager::findByID(int id) {
    for(auto& sp : SoilPollutionSet) {
        if(sp.zoneID == id) return &sp;
    }

    return nullptr;
}

const SoilPollution* SoilPollutionManager::findByID(int id) const {
    for(auto& sp : SoilPollutionSet) {
        if(sp.zoneID == id) return &sp;
    }

    return nullptr;
}

bool SoilPollutionManager::isOverlap(const SoilPollution& _sp) const {
    for(const auto& sp : SoilPollutionSet) {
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
    SoilPollutionSet.push_back(newSp);
    return newSp.zoneID;
}
