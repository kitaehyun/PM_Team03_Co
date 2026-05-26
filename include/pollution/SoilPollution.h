#pragma once

#include "pollution/Pollution.h"

struct PollutionRect {
    int x;
    int y;
    int width;
    int height;

    bool contains(int px, int py) const;
    bool intersects(const PollutionRect& other) const;
};

class SoilPollution {
public:
    SoilPollution(int x, int y, int width, int height, Pollution pollution);

    bool contains(int x, int y) const;
    const Pollution& getPollution() const;
    int purify(int amount);
    int pollute(int amount);
    int getZoneId() const;
    const PollutionRect& getZone() const;

    void setZoneId(int id);
    void setPurificationPower(int value);
    void setPollutionRate(int value);
    void dailyUpdate();

private:
    PollutionRect zone;
    int zoneId;
    Pollution pollution;
    int purificationPower;
    int pollutionRate;
};
