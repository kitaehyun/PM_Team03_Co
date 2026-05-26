#include "shop/Shop.h"

#include "item/Item.h"
#include "player/Player.h"

#include <iostream>

Shop::Shop() {
    addItem({"potato_seed", 10, 1});
    addItem({"carrot_seed", 20, 2});
    addItem({"purifier_core", 100, 3});
    addItem({"wood_plank", 30, 1});
    addItem({"metal_part", 60, 2});
    addItem({"baby_chicken", 120, 3});
}

void Shop::addItem(const ShopItem& item) {
    items.push_back(item);
}

void Shop::printItems(const Player& player, const ItemDatabase& db) const {
    std::cout << "Shop items\n";
    for (std::size_t i = 0; i < items.size(); ++i) {
        const ShopItem& shopItem = items[i];
        const ItemData* itemData = db.findItem(shopItem.itemId);
        const std::string displayName = itemData == nullptr ? shopItem.itemId : itemData->name;
        const int maxStack = itemData == nullptr ? 1 : itemData->maxStack;

        std::cout << (i + 1) << ". " << displayName
                  << " [" << shopItem.itemId << "]"
                  << " price: " << shopItem.price
                  << " level: " << shopItem.requiredLevel
                  << " max stack: " << maxStack;

        if (player.getLevel() < shopItem.requiredLevel) {
            std::cout << " (locked)";
        }

        std::cout << '\n';
    }
}

bool Shop::buy(Player& player, const std::string& itemId, int quantity, const ItemDatabase& db) {
    if (quantity <= 0) {
        return false;
    }

    const ShopItem* shopItem = nullptr;
    for (const ShopItem& item : items) {
        if (item.itemId == itemId) {
            shopItem = &item;
            break;
        }
    }

    if (shopItem == nullptr || player.getLevel() < shopItem->requiredLevel) {
        return false;
    }

    const ItemData* itemData = db.findItem(itemId);
    if (itemData == nullptr) {
        return false;
    }

    const int totalPrice = shopItem->price * quantity;
    if (totalPrice < 0 || player.getMoney() < totalPrice) {
        return false;
    }

    const Item purchasedItem(itemData->id, itemData->name, quantity, shopItem->price, itemData->maxStack);
    if (!player.getInventory().canAddItem(purchasedItem)) {
        return false;
    }

    if (!player.spendMoney(totalPrice)) {
        return false;
    }

    if (!player.getInventory().addItem(purchasedItem)) {
        player.earnMoney(totalPrice);
        return false;
    }

    return true;
}

const std::vector<ShopItem>& Shop::getItems() const {
    return items;
}
