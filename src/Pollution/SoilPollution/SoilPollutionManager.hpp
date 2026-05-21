#pragma once

#include "../Pollution.hpp"
#include "SoilPollution.hpp"
#include <vector>

class SoilPollutionManager {
public:
    SoilPollutionManager();
    SoilPollution* findByPosition(int x, int y);
    const SoilPollution* findByPosition(int x, int y) const;
    SoilPollution* findByID(int id);
    const SoilPollution* findByID(int id) const;
    bool isOverlap(const SoilPollution& _sp) const;
    double meanSoilPollutionValue() const;
    void SoilPollutionUpdate();
    int createNewSoilPollution(int x, int y, int _width, int _height, int _pollutionValue);
    const std::vector<SoilPollution>& getSoilPollutionSet() const {return SoilPollutionSet;}


private:
    std::vector<SoilPollution> SoilPollutionSet;
    int nextZoneID;
};
