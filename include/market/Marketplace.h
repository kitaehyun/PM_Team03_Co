#pragma once

#include <iosfwd>
#include <map>
#include <string>

class ItemDatabase;
class Player;
class BuildingManager;

struct MarketPrice {
    int basePrice;
    int currentPrice;
    int minPrice;
    int maxPrice;
};

class Marketplace {
public:
    Marketplace();

    int getPrice(const std::string& itemName) const;
    int getSellPrice(const std::string& itemId) const;
    bool canSell(const std::string& itemId) const;
    bool sell(Player& player, const std::string& itemId, int quantity);
    void printSellableItems(const Player& player, const ItemDatabase& db) const;
    void updateDailyPrices();

    void printPrices() const;

    // 건축물 업그레이드 상점 메뉴
    void showBuildingUpgradeShop(Player& player, BuildingManager& buildingManager);

    void save(std::ostream& out) const;
    void load(std::istream& in);

private:
    std::map<std::string, MarketPrice> prices;
};
