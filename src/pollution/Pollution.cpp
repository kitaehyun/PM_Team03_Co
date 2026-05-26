#include "pollution/Pollution.h"

#include <algorithm>
#include <cstdlib>

Pollution::Pollution() : value(0) {}

Pollution::Pollution(int value) : value(0) {
    setValue(value);
}

PollutionStage Pollution::stage() const {
    if (value <= static_cast<int>(MaxValue * 0.075)) return PollutionStage::Clean;
    if (value <= static_cast<int>(MaxValue * 0.4)) return PollutionStage::Normal;
    if (value <= static_cast<int>(MaxValue * 0.75)) return PollutionStage::Extreme;
    if (value <= static_cast<int>(MaxValue * 0.9)) return PollutionStage::Insane;
    return PollutionStage::Torment;
}

std::string Pollution::stageName() const {
    switch (stage()) {
    case PollutionStage::Clean: return "Clean";
    case PollutionStage::Normal: return "Normal";
    case PollutionStage::Extreme: return "Extreme";
    case PollutionStage::Insane: return "Insane";
    case PollutionStage::Torment: return "Torment";
    }
    return "Unknown";
}

void Pollution::decrease(int amount) {
    setValue(value - std::max(0, amount));
}

void Pollution::increase(int amount) {
    setValue(value + std::max(0, amount));
}

void Pollution::setValue(int newValue) {
    value = std::clamp(std::abs(newValue), 0, MaxValue);
}

int Pollution::getValue() const {
    return value;
}

bool Pollution::isClean() const {
    return stage() == PollutionStage::Clean;
}

Pollution operator+(const Pollution& left, const Pollution& right) {
    return Pollution(left.value + right.value);
}

Pollution operator-(const Pollution& left, const Pollution& right) {
    return Pollution(left.value - right.value);
}

Pollution& Pollution::operator+=(const Pollution& other) {
    *this = *this + other;
    return *this;
}

Pollution& Pollution::operator-=(const Pollution& other) {
    *this = *this - other;
    return *this;
}

Pollution::operator int() const {
    return value;
}
