#include "AirPollution.hpp"

AirPollution::AirPollution(): pollution(0), purificationPower(0) {}

/** 
 * @brief Decrease pollution in AirPollution class.
 * 
 * The return value is actual decreased amount of pollution.
 * 
 * @param amount Amount of polluton decrement.
*/
int AirPollution::purify(int amount) {
    Pollution prev_pollution = pollution;
    pollution.decrease(amount);
    return static_cast<int>(prev_pollution - pollution);
}

/** 
 * @brief Increase pollution in AirPollution class.
 * 
 * The return value is actual increased amount of pollution.
 * 
 * @param amount Amount of polluton increment.
*/
int AirPollution::pollute(int amount) {
    Pollution prev_pollution = pollution;
    pollution.increase(amount);
    return static_cast<int>(pollution - prev_pollution);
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
