#pragma once

#include "../Pollution.hpp"

class AirPollution {
public:
    const Pollution& getPollution() const {return pollution;}
    int purify(int amount);
    int pollute(int amount);
    
    friend class PollutionSystem;

private:
    AirPollution();

    void setPurificationPower(int value);
    void setPollutionRate(int value);
    void dailyUpdate();
        
    Pollution pollution;
    int purificationPower;
    int pollutionRate;
};