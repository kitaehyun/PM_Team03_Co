#include "Pollution.hpp"

Pollution::Pollution(): pollution_value(0) {}
Pollution::Pollution(int _pollution_value): pollution_value(_pollution_value) {
    if(pollution_value < 0) pollution_value *= (-1);
}

PollutionStage Pollution::stage() const{
    if(pollution_value <= PollutionStage::Clean) return Clean;
    if(pollution_value <= PollutionStage::Normal) return Normal;
    if(pollution_value <= PollutionStage::Extreme) return Extreme;
    if(pollution_value <= PollutionStage::Insane) return Insane;
    if(pollution_value <= PollutionStage::Max_PollutionValue) return Torment;
    std::cout << "Invalid pollution_value!\n"; // 다버깅용
    exit(1); 
}

std::string Pollution::stageName() const {
    switch(stage()) {
        case Clean:
            return "Clean";
        case Normal:
            return "Normal";
        case Extreme:
            return "Extreme";
        case Insane:
            return "Insane";
        case Torment:
            return "Torment";
    }
    return "sometingWrong";
}

const Pollution operator+(const Pollution& p1, const Pollution& p2) {
    int sum = p1.pollution_value + p2.pollution_value;
    return (sum <= PollutionStage::Max_PollutionValue) ? Pollution(sum) : Pollution(PollutionStage::Max_PollutionValue);
}

const Pollution operator-(const Pollution& p1, const Pollution& p2){
    int sub = p1.pollution_value - p2.pollution_value;
    return (sub >=0) ? Pollution(sub) : Pollution(0);
}          

Pollution& Pollution::operator+=(const Pollution p) {
    *this = *this + p;
    return *this;
}

Pollution& Pollution::operator-=(const Pollution p) {
    *this = *this - p;
    return *this;
}