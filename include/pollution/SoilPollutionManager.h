#pragma once

#include "pollution/SoilPollution.h"

#include <vector>

class SoilPollutionManager {
public:
    SoilPollutionManager();

    SoilPollution* findByPosition(int x, int y);
    const SoilPollution* findByPosition(int x, int y) const;
    SoilPollution* findById(int id);
    const SoilPollution* findById(int id) const;
    bool isOverlap(const SoilPollution& pollution) const;
    double meanSoilPollutionValue() const;

    int createNewSoilPollution(int x, int y, int width, int height, int pollutionValue);
    const std::vector<SoilPollution>& getSoilPollutionSet() const;
    void dailyUpdate();
    void setPollutionRate(int value);
    int purifyAt(int x, int y, int amount);

private:
    std::vector<SoilPollution> soilPollutionSet;
    int nextZoneId;
};
