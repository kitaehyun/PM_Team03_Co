#pragma once

#include <iostream>
#include <string>

enum PollutionStage {
    Max_PollutionValue = 200,
    Clean =   static_cast<int>(Max_PollutionValue*0.075), // Game Clear
    Normal =  static_cast<int>(Max_PollutionValue*0.4),
    Extreme = static_cast<int>(Max_PollutionValue*0.75),
    Insane = static_cast<int>(Max_PollutionValue*0.9),
    Torment // Game Over
};



class Pollution {
public:
    Pollution();
    Pollution(int _pollution_value);
    PollutionStage stage() const;
    void decrease(int delta) {*this -= delta;}
    void increase(int delta) {*this += delta;}
    void setPollutionValue(int new_pollution_value) {pollution_value = new_pollution_value;}
    int getPollutionValue() const {return pollution_value;}
    bool isClean() const {return (stage() == PollutionStage::Clean) ? true:false;}
    std::string stageName() const;

    friend const Pollution operator+(const Pollution& p1, const Pollution& p2);
    Pollution& operator+=(const Pollution p);
    friend const Pollution operator-(const Pollution& p1, const Pollution& p2);
    Pollution& operator-=(const Pollution p);
    
    operator int() const {
        return pollution_value;
    }

private:
    int pollution_value;
};