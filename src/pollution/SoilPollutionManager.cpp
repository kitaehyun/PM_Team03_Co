#include "pollution/SoilPollutionManager.h"

SoilPollutionManager::SoilPollutionManager() : nextZoneId(0) {
    createNewSoilPollution(0, 0, 6, 5, 70);
    createNewSoilPollution(6, 4, 5, 5, 90);
    createNewSoilPollution(11, 8, 6, 5, 60);
}

void SoilPollutionManager::dailyUpdate() {
    for (SoilPollution& pollution : soilPollutionSet) {
        pollution.dailyUpdate();
    }
}

double SoilPollutionManager::meanSoilPollutionValue() const {
    if (soilPollutionSet.empty()) {
        return 0.0;
    }

    double total = 0.0;
    for (const SoilPollution& pollution : soilPollutionSet) {
        total += pollution.getPollution().getValue();
    }

    return total / static_cast<double>(soilPollutionSet.size());
}

SoilPollution* SoilPollutionManager::findByPosition(int x, int y) {
    for (SoilPollution& pollution : soilPollutionSet) {
        if (pollution.contains(x, y)) {
            return &pollution;
        }
    }

    return nullptr;
}

const SoilPollution* SoilPollutionManager::findByPosition(int x, int y) const {
    for (const SoilPollution& pollution : soilPollutionSet) {
        if (pollution.contains(x, y)) {
            return &pollution;
        }
    }

    return nullptr;
}

SoilPollution* SoilPollutionManager::findById(int id) {
    for (SoilPollution& pollution : soilPollutionSet) {
        if (pollution.getZoneId() == id) {
            return &pollution;
        }
    }

    return nullptr;
}

const SoilPollution* SoilPollutionManager::findById(int id) const {
    for (const SoilPollution& pollution : soilPollutionSet) {
        if (pollution.getZoneId() == id) {
            return &pollution;
        }
    }

    return nullptr;
}

bool SoilPollutionManager::isOverlap(const SoilPollution& pollution) const {
    for (const SoilPollution& existing : soilPollutionSet) {
        if (existing.getZone().intersects(pollution.getZone())) {
            return true;
        }
    }

    return false;
}

int SoilPollutionManager::createNewSoilPollution(int x, int y, int width, int height, int pollutionValue) {
    SoilPollution pollution(x, y, width, height, Pollution(pollutionValue));
    if (isOverlap(pollution)) {
        return -1;
    }

    pollution.setZoneId(nextZoneId++);
    soilPollutionSet.push_back(pollution);
    return pollution.getZoneId();
}

const std::vector<SoilPollution>& SoilPollutionManager::getSoilPollutionSet() const {
    return soilPollutionSet;
}

void SoilPollutionManager::setPollutionRate(int value) {
    for (SoilPollution& pollution : soilPollutionSet) {
        pollution.setPollutionRate(value);
    }
}

int SoilPollutionManager::purifyAt(int x, int y, int amount) {
    SoilPollution* pollution = findByPosition(x, y);
    return pollution == nullptr ? 0 : pollution->purify(amount);
}
