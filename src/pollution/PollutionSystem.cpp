#include "pollution/PollutionSystem.h"

#include <cmath>

PollutionSystem::PollutionSystem() = default;

double PollutionSystem::getGeneralPollutionValue() const {
    const double soil = soilPollutionManager.meanSoilPollutionValue();
    const int water = waterPollution.getPollution().getValue();
    const int air = airPollution.getPollution().getValue();
    return 0.4 * soil + 0.2 * water + 0.4 * air;
}

PollutionStage PollutionSystem::getGeneralStage() const {
    return Pollution(static_cast<int>(std::round(getGeneralPollutionValue()))).stage();
}

std::string PollutionSystem::getGeneralStageName() const {
    return Pollution(static_cast<int>(std::round(getGeneralPollutionValue()))).stageName();
}

SoilPollutionManager& PollutionSystem::getSoilPollutionManager() {
    return soilPollutionManager;
}

const SoilPollutionManager& PollutionSystem::getSoilPollutionManager() const {
    return soilPollutionManager;
}

WaterPollution& PollutionSystem::getWaterPollution() {
    return waterPollution;
}

const WaterPollution& PollutionSystem::getWaterPollution() const {
    return waterPollution;
}

AirPollution& PollutionSystem::getAirPollution() {
    return airPollution;
}

const AirPollution& PollutionSystem::getAirPollution() const {
    return airPollution;
}

void PollutionSystem::dailyUpdate() {
    const double general = getGeneralPollutionValue();
    soilPollutionManager.setPollutionRate(static_cast<int>(std::floor(general * 0.04)));
    waterPollution.setPollutionRate(static_cast<int>(std::floor(general * 0.02)));
    airPollution.setPollutionRate(static_cast<int>(std::floor(general * 0.04)));

    soilPollutionManager.dailyUpdate();
    waterPollution.dailyUpdate();
    airPollution.dailyUpdate();
}

int PollutionSystem::purifyAt(int x, int y, int amount) {
    const int soilPurified = soilPollutionManager.purifyAt(x, y, amount);
    const int waterPurified = waterPollution.purify(amount / 3);
    const int airPurified = airPollution.purify(amount / 3);
    return soilPurified + waterPurified + airPurified;
}

void PollutionSystem::purifyAll(int amount) {
    for (const SoilPollution& zone : soilPollutionManager.getSoilPollutionSet()) {
        const PollutionRect& rect = zone.getZone();
        soilPollutionManager.purifyAt(rect.x, rect.y, amount);
    }
    waterPollution.purify(amount);
    airPollution.purify(amount);
}
