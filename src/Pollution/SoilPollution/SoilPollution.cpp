#include "SoilPollution.hpp"


SoilPollution::SoilPollution(int x, int y, int _width, int _height, Pollution _pollution): zone({x, y, _width, _height}), pollution(_pollution), purificationPower(0) {
}

bool SoilPollution::isContain(int x, int y) const {
    return zone.contains(x,y);
}

int SoilPollution::purify(int amount) {
    Pollution prev_pollution = pollution;
    pollution.decrease(amount);
    return static_cast<int>(prev_pollution - pollution);
}

int SoilPollution::pollute(int amount) {
    Pollution prev_pollution = pollution;
    pollution.increase(amount);
    return static_cast<int>(pollution - prev_pollution);
}

void SoilPollution::dailyUpdate() {
    pollute(pollutionRate);
    purify(purificationPower);
}

void SoilPollution::setPurificationPower(int value) {
    purificationPower = value;
}

void SoilPollution::setPollutionRate(int value) {
    pollutionRate = value;
}