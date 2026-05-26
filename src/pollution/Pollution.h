#pragma once

#include <string>

enum class PollutionStage {
    Clean,
    Normal,
    Extreme,
    Insane,
    Torment
};

class Pollution {
public:
    static constexpr int MaxValue = 200;

    Pollution();
    explicit Pollution(int value);

    PollutionStage stage() const;
    std::string stageName() const;

    void decrease(int amount);
    void increase(int amount);
    void setValue(int value);
    int getValue() const;
    bool isClean() const;

    friend Pollution operator+(const Pollution& left, const Pollution& right);
    friend Pollution operator-(const Pollution& left, const Pollution& right);
    Pollution& operator+=(const Pollution& other);
    Pollution& operator-=(const Pollution& other);

    explicit operator int() const;

private:
    int value;
};
