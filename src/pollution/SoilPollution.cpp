#include "pollution/SoilPollution.h"

bool PollutionRect::contains(int px, int py) const {
    return px >= x && px < x + width && py >= y && py < y + height;
}

bool PollutionRect::intersects(const PollutionRect& other) const {
    return x < other.x + other.width &&
           x + width > other.x &&
           y < other.y + other.height &&
           y + height > other.y;
}

SoilPollution::SoilPollution(int x, int y, int width, int height, Pollution pollution)
    : zone{x, y, width, height},
      zoneId(-1),
      pollution(pollution),
      purificationPower(0),
      pollutionRate(0) {}

bool SoilPollution::contains(int x, int y) const {
    return zone.contains(x, y);
}

const Pollution& SoilPollution::getPollution() const {
    return pollution;
}

int SoilPollution::purify(int amount) {
    const int before = pollution.getValue();
    pollution.decrease(amount);
    return before - pollution.getValue();
}

int SoilPollution::pollute(int amount) {
    const int before = pollution.getValue();
    pollution.increase(amount);
    return pollution.getValue() - before;
}

int SoilPollution::getZoneId() const {
    return zoneId;
}

const PollutionRect& SoilPollution::getZone() const {
    return zone;
}

void SoilPollution::setZoneId(int id) {
    zoneId = id;
}

void SoilPollution::setPurificationPower(int value) {
    purificationPower = value;
}

void SoilPollution::setPollutionRate(int value) {
    pollutionRate = value;
}

void SoilPollution::dailyUpdate() {
    pollute(pollutionRate);
    purify(purificationPower);
}
