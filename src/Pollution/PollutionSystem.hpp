#pragma once

#include "AirPollution/AirPollution.hpp"
#include "SoilPollution/SoilPollutionManager.hpp"
#include "WaterPollution/WaterPollution.hpp"
#include <cmath>
#include <random>

class PollutionSystem {
public:
    PollutionSystem();
    
    double getGeneralPollutionValue() const;
    SoilPollutionManager& getSoilPollutionManager() {return soilPollutionManager;}
    const SoilPollutionManager& getSoilPollutionManager() const {return soilPollutionManager;}
    WaterPollution& getWaterPollution() {return waterPollution;}
    const WaterPollution& getWaterPollution() const {return waterPollution;}
    AirPollution& getAirPollution() {return airPollution;}
    const AirPollution& getAirPollution() const;
    void dailyUpdate();


    void savePollutionState();

private: 
    SoilPollutionManager soilPollutionManager;
    WaterPollution waterPollution;
    AirPollution airPollution;
};