#pragma once

#include "pollution/Pollution.h"

class WaterPollution {
public:
    WaterPollution();

    const Pollution& getPollution() const;
    int purify(int amount);
    int pollute(int amount);
    void setPurificationPower(int value);
    void setPollutionRate(int value);
    void dailyUpdate();

private:
    Pollution pollution;
    int purificationPower;
    int pollutionRate;
};
