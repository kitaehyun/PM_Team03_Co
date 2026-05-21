#include "SoilPollution.hpp"


SoilPollution::SoilPollution(int x, int y, int _width, int _height, Pollution _pollution): zone({x, y, _width, _height}), pollution(_pollution), purificationPower(0) {
}

SoilPollution::~SoilPollution() {
}

bool SoilPollution::isContain(int x, int y) const {
    return zone.contains(x,y);
}

void SoilPollution::purify(int amount) {
    pollution -= amount;
}

void SoilPollution::pollute(int amount) {
    pollution += amount;
}

void SoilPollution::dailyUpdate() {
    purify(purificationPower);
}

void SoilPollution::setPurificationPower(int value) {
    purificationPower = value;
}