#pragma once

#include <iosfwd>
#include <map>
#include <string>

class Player;
class BuildingManager;

class Marketplace {
public:
    Marketplace();

    int getPrice(const std::string& itemName) const;
    bool sell(Player& player, const std::string& itemName, int quantity);

    void printPrices() const;

    // 건축물 업그레이드 상점 메뉴
    void showBuildingUpgradeShop(Player& player, BuildingManager& buildingManager);

    void save(std::ostream& out) const;
    void load(std::istream& in);

private:
    std::map<std::string, int> prices;
};
