#pragma once

#include "pollution/AirPollution.h"
#include "pollution/SoilPollutionManager.h"
#include "pollution/WaterPollution.h"

class PollutionSystem {
public:
    PollutionSystem();

    double getGeneralPollutionValue() const;
    PollutionStage getGeneralStage() const;
    std::string getGeneralStageName() const;

    SoilPollutionManager& getSoilPollutionManager();
    const SoilPollutionManager& getSoilPollutionManager() const;
    WaterPollution& getWaterPollution();
    const WaterPollution& getWaterPollution() const;
    AirPollution& getAirPollution();
    const AirPollution& getAirPollution() const;

    void dailyUpdate();
    int purifyAt(int x, int y, int amount);
    void purifyAll(int amount);

private:
    SoilPollutionManager soilPollutionManager;
    WaterPollution waterPollution;
    AirPollution airPollution;
};
