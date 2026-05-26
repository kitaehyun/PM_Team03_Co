#include "market/Marketplace.h"

#include "item/Item.h"
#include "item/ItemDatabase.h"
#include "player/Player.h"

#include <iostream>
#include <istream>
#include <ostream>
#include <sstream>

Marketplace::Marketplace()
    : prices{
          {"potato", {20, 20, 10, 35}},
          {"carrot", {35, 35, 20, 55}},
          {"purifier_core", {40, 40, 20, 70}},
          {"wood_plank", {10, 10, 5, 20}},
          {"metal_part", {25, 25, 10, 45}},
      } {}

int Marketplace::getPrice(const std::string& itemName) const {
    return getSellPrice(itemName);
}

int Marketplace::getSellPrice(const std::string& itemId) const {
    auto found = prices.find(itemId);
    if (found != prices.end()) {
        return found->second.currentPrice;
    }

    const ItemDatabase itemDatabase;
    for (const ItemData& item : itemDatabase.getAllItems()) {
        if (item.id == itemId || item.name == itemId) {
            found = prices.find(item.id);
            if (found != prices.end()) {
                return found->second.currentPrice;
            }

            return item.baseSellPrice;
        }
    }

    return 0;
}

bool Marketplace::canSell(const std::string& itemId) const {
    return getSellPrice(itemId) > 0;
}

bool Marketplace::sell(Player& player, const std::string& itemId, int quantity) {
    if (quantity <= 0 || !canSell(itemId)) {
        return false;
    }

    const int price = getSellPrice(itemId);
    if (!player.getInventory().hasItem(itemId, quantity)) {
        return false;
    }

    if (!player.getInventory().removeItem(itemId, quantity)) {
        return false;
    }

    player.earnMoney(price * quantity);
    return true;
}

void Marketplace::printSellableItems(const Player& player, const ItemDatabase& db) const {
    std::cout << "Sellable items\n";

    int index = 1;
    for (const auto& pair : prices) {
        const std::string& itemId = pair.first;
        const int quantity = player.getInventory().getTotalQuantity(itemId);
        if (quantity <= 0) {
            continue;
        }

        const ItemData* itemData = db.findItem(itemId);
        const std::string displayName = itemData == nullptr ? itemId : itemData->name;

        std::cout << index << ". " << displayName
                  << " [" << itemId << "]"
                  << " owned: " << quantity
                  << " price: " << pair.second.currentPrice << '\n';
        ++index;
    }

    if (index == 1) {
        std::cout << "- No sellable items in inventory.\n";
    }
}

void Marketplace::updateDailyPrices() {
    for (auto& pair : prices) {
        // TODO: implement random daily price changes later.
        pair.second.currentPrice = pair.second.basePrice;
    }
}

void Marketplace::printPrices() const {
    std::cout << "Market prices:\n";
    for (const auto& pair : prices) {
        std::cout << "- " << pair.first << ": " << pair.second.currentPrice
                  << " (base: " << pair.second.basePrice
                  << ", range: " << pair.second.minPrice
                  << "-" << pair.second.maxPrice << ")\n";
    }
}

void Marketplace::save(std::ostream& out) const {
    // Marketplace format:
    // priceCount
    // itemId basePrice currentPrice minPrice maxPrice
    out << prices.size() << '\n';
    for (const auto& pair : prices) {
        out << pair.first << ' '
            << pair.second.basePrice << ' '
            << pair.second.currentPrice << ' '
            << pair.second.minPrice << ' '
            << pair.second.maxPrice << '\n';
    }
}

void Marketplace::load(std::istream& in) {
    std::size_t priceCount = 0;
    in >> priceCount;

    const ItemDatabase itemDatabase;
    for (std::size_t i = 0; i < priceCount; ++i) {
        std::string line;
        std::getline(in >> std::ws, line);

        std::istringstream lineStream(line);
        std::string itemIdOrName;
        int basePrice = 0;
        lineStream >> itemIdOrName >> basePrice;
        if (!lineStream) {
            in.setstate(std::ios::failbit);
            return;
        }

        std::string itemId = itemIdOrName;
        for (const ItemData& item : itemDatabase.getAllItems()) {
            if (item.id == itemIdOrName || item.name == itemIdOrName) {
                itemId = item.id;
                break;
            }
        }

        MarketPrice loadedPrice{basePrice, basePrice, basePrice, basePrice};
        lineStream >> loadedPrice.currentPrice >> loadedPrice.minPrice >> loadedPrice.maxPrice;

        auto existing = prices.find(itemId);
        if (existing != prices.end() && !lineStream.fail()) {
            existing->second = loadedPrice;
        } else if (existing != prices.end()) {
            existing->second.currentPrice = basePrice;
        } else if (!lineStream.fail()) {
            prices[itemId] = loadedPrice;
        } else {
            prices[itemId] = {basePrice, basePrice, basePrice, basePrice};
        }
    }
}
