#include "WaterPollution.hpp"

WaterPollution::WaterPollution() {}

int WaterPollution::purify(int amount) {
    Pollution prev_pollution = pollution;
    pollution.decrease(amount);
    return static_cast<int>(prev_pollution - pollution);
}

int WaterPollution::pollute(int amount) {
    Pollution prev_pollution = pollution;
    pollution.increase(amount);
    return static_cast<int>(pollution - prev_pollution);
}

void WaterPollution::dailyUpdate() {
    pollute(pollutionRate);
    pollute(purificationPower);
}

void WaterPollution::setPurificationPower(int value) {
    purificationPower = value;
}

void WaterPollution::setPollutionRate(int value) {
    pollutionRate = value;
}