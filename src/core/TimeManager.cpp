#include "core/TimeManager.h"

#include <istream>
#include <ostream>

TimeManager::TimeManager() : currentDay(1) {}

void TimeManager::nextDay() {
    ++currentDay;
}

int TimeManager::getCurrentDay() const {
    return currentDay;
}

void TimeManager::save(std::ostream& out) const {
    out << currentDay << '\n';
}

void TimeManager::load(std::istream& in) {
    in >> currentDay;
    if (currentDay < 1) {
        currentDay = 1;
    }
}
