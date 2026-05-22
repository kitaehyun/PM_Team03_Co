#pragma once

#include "../Pollution.hpp"
#include <SFML/Graphics/Rect.hpp>

class SoilPollution {
public:
    
    bool isContain(int x, int y) const;
    const Pollution& getPollution() const {return pollution;}
    int purify(int amount);
    int pollute(int amount);
    int getZoneID() const {return zoneID;}
    sf::IntRect getZone() const {return zone;}
    

    friend class SoilPollutionManager;
    
private:
    SoilPollution(int x, int y, int _width, int _height, Pollution _pollution);
    
    void setPurificationPower(int value);
    void setPollutionRate(int value);
    void dailyUpdate();

    sf::IntRect zone;
    int zoneID;
    Pollution pollution;
    int purificationPower;
    int pollutionRate;
};