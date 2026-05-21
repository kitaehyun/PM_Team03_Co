#pragma once

#include "../Pollution.hpp"
#include <SFML/Graphics/Rect.hpp>
#include <ostream>

class SoilPollution {
public:    
    ~SoilPollution();
    
    bool isContain(int x, int y) const;
    const Pollution& getPollution() const {return pollution;}
    void purify(int amount);
    void pollute(int amount);
    void dailyUpdate();
    int getZoneID() const {return zoneID;}
    sf::IntRect getZone() const {return zone;}
    void setPurificationPower(int value);

    friend class SoilPollutionManager;
    
private:
    SoilPollution(int x, int y, int _width, int _height, Pollution _pollution);
    sf::IntRect zone;
    int zoneID;
    Pollution pollution;
    int purificationPower;
};