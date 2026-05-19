#include "market/Marketplace.h"

#include "item/Item.h"
#include "player/Player.h"

#include <iostream>
#include <istream>
#include <ostream>

Marketplace::Marketplace()
    : prices{{"Potato", 20}, {"Carrot", 30}, {"Wheat", 40}} {}

int Marketplace::getPrice(const std::string& itemName) const {
    auto found = prices.find(itemName);
    if (found == prices.end()) {
        return 0;
    }

    return found->second;
}

bool Marketplace::sell(Player& player, const std::string& itemName, int quantity) {
    if (quantity <= 0) {
        return false;
    }

    // 인벤토리에서 아이템 찾기
    const Item* item = player.getInventory().findItem(itemName);
    if (item == nullptr || item->getQuantity() < quantity) {
        return false;
    }

    // 아이템 자체의 basePrice 사용 (등급별 가격이 이미 반영되어 있음)
    const int price = item->getBasePrice();
    if (price <= 0) {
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
