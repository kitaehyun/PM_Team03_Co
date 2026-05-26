#pragma once

#include "../Pollution.hpp"
#include "SoilPollution.hpp"
#include <vector>

class SoilPollutionManager {
public:
    
    SoilPollution* findByPosition(int x, int y);
    const SoilPollution* findByPosition(int x, int y) const;
    SoilPollution* findByID(int id);
    const SoilPollution* findByID(int id) const;
    bool isOverlap(const SoilPollution& _sp) const;
    double meanSoilPollutionValue() const;
    
    int createNewSoilPollution(int x, int y, int _width, int _height, int _pollutionValue);
    const std::vector<SoilPollution>& getSoilPollutionSet() const {return soilPollutionSet;}
    std::vector<SoilPollution>& getSoilPollutionSet() {return soilPollutionSet;} // Is it needed?

    friend class PollutionSystem;

private:
    SoilPollutionManager();

    void dailyUpdate();
    void setPollutionRate(int value);

    std::vector<SoilPollution> soilPollutionSet;
    int nextZoneID;
};
