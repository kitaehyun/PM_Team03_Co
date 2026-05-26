#pragma once

#include <iosfwd>

class TimeManager {
public:
    TimeManager();

    void nextDay();
    int getCurrentDay() const;

    void save(std::ostream& out) const;
    void load(std::istream& in);

private:
    int currentDay;
};
