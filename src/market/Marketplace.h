#pragma once

#include <iosfwd>
#include <map>
#include <string>

class Player;

class Marketplace {
public:
    Marketplace();

    int getPrice(const std::string& itemName) const;
    bool sell(Player& player, const std::string& itemName, int quantity);

    void printPrices() const;

    void save(std::ostream& out) const;
    void load(std::istream& in);

private:
    std::map<std::string, int> prices;
};
