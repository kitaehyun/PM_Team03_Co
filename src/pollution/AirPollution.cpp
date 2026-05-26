#include "pollution/AirPollution.h"

AirPollution::AirPollution() : pollution(30), purificationPower(0), pollutionRate(0) {}

const Pollution& AirPollution::getPollution() const {
    return pollution;
}

int AirPollution::purify(int amount) {
    const int before = pollution.getValue();
    pollution.decrease(amount);
    return before - pollution.getValue();
}

int AirPollution::pollute(int amount) {
    const int before = pollution.getValue();
    pollution.increase(amount);
    return pollution.getValue() - before;
}

void AirPollution::setPurificationPower(int value) {
    purificationPower = value;
}

void AirPollution::setPollutionRate(int value) {
    pollutionRate = value;
}

void AirPollution::dailyUpdate() {
    pollute(pollutionRate);
    purify(purificationPower);
}
