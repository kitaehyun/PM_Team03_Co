#include "market/Marketplace.h"

#include "item/Item.h"
#include "item/ItemDatabase.h"
#include "player/Player.h"

#include <iostream>
#include <istream>
#include <ostream>

Marketplace::Marketplace() {
    const ItemDatabase itemDatabase;
    for (const ItemData& item : itemDatabase.getItemsByType(ItemType::CropProduct)) {
        prices[item.id] = item.baseSellPrice;
    }
}

int Marketplace::getPrice(const std::string& itemName) const {
    auto found = prices.find(itemName);
    if (found != prices.end()) {
        return found->second;
    }

    const ItemDatabase itemDatabase;
    for (const ItemData& item : itemDatabase.getAllItems()) {
        if (item.id == itemName || item.name == itemName) {
            found = prices.find(item.id);
            if (found != prices.end()) {
                return found->second;
            }

            found = prices.find(item.name);
            return found == prices.end() ? item.baseSellPrice : found->second;
        }
    }

    return 0;
}

bool Marketplace::sell(Player& player, const std::string& itemName, int quantity) {
    if (quantity <= 0) {
        return false;
    }

    const int price = getPrice(itemName);
    if (price <= 0 || !player.getInventory().hasItem(itemName, quantity)) {
        return false;
    }

    if (!player.getInventory().removeItem(itemName, quantity)) {
        return false;
    }

    player.earnMoney(price * quantity);
    return true;
}

void Marketplace::printPrices() const {
    std::cout << "Market prices:\n";
    for (const auto& pair : prices) {
        std::cout << "- " << pair.first << ": " << pair.second << '\n';
    }
}

void Marketplace::save(std::ostream& out) const {
    out << prices.size() << '\n';
    for (const auto& pair : prices) {
        out << pair.first << ' ' << pair.second << '\n';
    }
}

void Marketplace::load(std::istream& in) {
    prices.clear();

    std::size_t priceCount = 0;
    in >> priceCount;

    for (std::size_t i = 0; i < priceCount; ++i) {
        std::string name;
        int price = 0;
        in >> name >> price;
        if (in) {
            prices[name] = price;
        }
    }
}
