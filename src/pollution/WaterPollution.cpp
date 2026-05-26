#include "pollution/WaterPollution.h"

WaterPollution::WaterPollution() : pollution(40), purificationPower(0), pollutionRate(0) {}

const Pollution& WaterPollution::getPollution() const {
    return pollution;
}

int WaterPollution::purify(int amount) {
    const int before = pollution.getValue();
    pollution.decrease(amount);
    return before - pollution.getValue();
}

int WaterPollution::pollute(int amount) {
    const int before = pollution.getValue();
    pollution.increase(amount);
    return pollution.getValue() - before;
}

void WaterPollution::setPurificationPower(int value) {
    purificationPower = value;
}

void WaterPollution::setPollutionRate(int value) {
    pollutionRate = value;
}

void WaterPollution::dailyUpdate() {
    pollute(pollutionRate);
    purify(purificationPower);
}
