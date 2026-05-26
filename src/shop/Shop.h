#pragma once

#include "item/ItemDatabase.h"

#include <string>
#include <vector>

class Player;

struct ShopItem {
    std::string itemId;
    int price;
    int requiredLevel;
};

class Shop {
public:
    Shop();

    void addItem(const ShopItem& item);
    void printItems(const Player& player, const ItemDatabase& db) const;
    bool buy(Player& player, const std::string& itemId, int quantity, const ItemDatabase& db);
    const std::vector<ShopItem>& getItems() const;

private:
    std::vector<ShopItem> items;
};
