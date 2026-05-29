#include "market/Marketplace.h"

#include "item/Item.h"
#include "item/ItemDatabase.h"
#include "player/Player.h"
#include "entity/BuildingManager.h"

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
    if (quantity <= 0) {
        return false;
    }

    const Item* item = player.getInventory().findItem(itemId);
    if (item == nullptr || item->getQuantity() < quantity) {
        return false;
    }

    int price = getSellPrice(itemId);
    if (price <= 0) {
        price = item->getBasePrice();
    }
    if (price <= 0) {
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

void Marketplace::showBuildingUpgradeShop(Player& player, BuildingManager& buildingManager) {
    while (true) {
        std::cout << "\n========== BUILDING UPGRADE SHOP ==========\n";
        std::cout << "Your Money: " << player.getMoney() << " Gold\n\n";
        
        // 거주지 정보
        std::cout << "1. Residence (Level " << buildingManager.getResidence().getLevel() << "/3)\n";
        int resCost = buildingManager.getResidence().getUpgradeCost();
        if (resCost > 0) {
            std::cout << "   -> Upgrade Cost: " << resCost << " Gold\n";
            std::cout << "   -> Reward: " << buildingManager.getResidence().getRewardExp() << " EXP\n";
            std::cout << "   -> Benefit: Exp Gain +" 
                      << (buildingManager.getResidence().getLevel() == 1 ? "10%" : "20%") << "\n";
        } else {
            std::cout << "   -> MAX LEVEL\n";
        }
        
        // 저장고 정보
        std::cout << "\n2. Storage (Level " << buildingManager.getStorage().getLevel() << "/3)\n";
        int storageCost = buildingManager.getStorage().getUpgradeCost();
        if (storageCost > 0) {
            std::cout << "   -> Upgrade Cost: " << storageCost << " Gold\n";
            std::cout << "   -> Reward: " << buildingManager.getStorage().getRewardExp() << " EXP\n";
            std::cout << "   -> Benefit: Storage Slots " 
                      << buildingManager.getStorage().getMaxSlots() << " -> "
                      << (buildingManager.getStorage().getLevel() == 1 ? 20 : 30) << "\n";
        } else {
            std::cout << "   -> MAX LEVEL\n";
        }
        
        // 축사 정보
        std::cout << "\n3. Barn (Level " << buildingManager.getBarn().getLevel() << "/3)\n";
        int barnCost = buildingManager.getBarn().getUpgradeCost();
        if (barnCost > 0) {
            std::cout << "   -> Upgrade Cost: " << barnCost << " Gold\n";
            std::cout << "   -> Reward: " << buildingManager.getBarn().getRewardExp() << " EXP\n";
            std::cout << "   -> Benefit: Animal Capacity " 
                      << buildingManager.getBarn().getMaxAnimals() << " -> "
                      << (buildingManager.getBarn().getLevel() == 1 ? 7 : 10) << "\n";
        } else {
            std::cout << "   -> MAX LEVEL\n";
        }
        
        // 온실 정보
        std::cout << "\n4. Greenhouse (Level " << buildingManager.getFarm().getLevel() << "/3)\n";
        int farmCost = buildingManager.getFarm().getUpgradeCost();
        if (farmCost > 0) {
            std::cout << "   -> Upgrade Cost: " << farmCost << " Gold\n";
            std::cout << "   -> Reward: " << buildingManager.getFarm().getRewardExp() << " EXP\n";
            std::cout << "   -> Benefit: Farm Plot Capacity " 
                      << buildingManager.getFarm().getMaxTiles() << " -> "
                      << (buildingManager.getFarm().getLevel() == 1 ? 30 : 60) << "\n";
        } else {
            std::cout << "   -> MAX LEVEL\n";
        }
        
        std::cout << "\n0. Exit\n";
        std::cout << "==========================================\n";
        std::cout << "Select building to upgrade: ";
        
        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input.\n";
            continue;
        }
        
        if (choice == 0) {
            std::cout << "Exiting upgrade shop.\n";
            break;
        }
        
        bool upgraded = false;
        int cost = 0;
        int expReward = 0;
        
        switch (choice) {
        case 1: // Residence
            cost = buildingManager.getResidence().getUpgradeCost();
            expReward = buildingManager.getResidence().getRewardExp();
            if (cost < 0) {
                std::cout << "\nResidence is already at MAX level!\n";
            } else if (player.getMoney() < cost) {
                std::cout << "\nNot enough money! You need " << cost << " Gold.\n";
            } else {
                player.spendMoney(cost);
                buildingManager.getResidence().upgrade();
                player.gainExp(static_cast<int>(expReward * buildingManager.getResidence().getExpMultiplier()));
                std::cout << "\n*** RESIDENCE UPGRADED TO LEVEL " 
                          << buildingManager.getResidence().getLevel() << " ***\n";
                std::cout << "    Exp multiplier is now " 
                          << buildingManager.getResidence().getExpMultiplier() << "x\n";
                std::cout << "    Gained " << expReward << " EXP!\n";
                upgraded = true;
            }
            break;
            
        case 2: // Storage
            cost = buildingManager.getStorage().getUpgradeCost();
            expReward = buildingManager.getStorage().getRewardExp();
            if (cost < 0) {
                std::cout << "\nStorage is already at MAX level!\n";
            } else if (player.getMoney() < cost) {
                std::cout << "\nNot enough money! You need " << cost << " Gold.\n";
            } else {
                player.spendMoney(cost);
                buildingManager.getStorage().upgrade();
                player.gainExp(static_cast<int>(expReward * buildingManager.getResidence().getExpMultiplier()));
                std::cout << "\n*** STORAGE UPGRADED TO LEVEL " 
                          << buildingManager.getStorage().getLevel() << " ***\n";
                std::cout << "    Storage capacity is now " 
                          << buildingManager.getStorage().getMaxSlots() << " slots\n";
                std::cout << "    Gained " << expReward << " EXP!\n";
                upgraded = true;
            }
            break;
            
        case 3: // Barn
            cost = buildingManager.getBarn().getUpgradeCost();
            expReward = buildingManager.getBarn().getRewardExp();
            if (cost < 0) {
                std::cout << "\nBarn is already at MAX level!\n";
            } else if (player.getMoney() < cost) {
                std::cout << "\nNot enough money! You need " << cost << " Gold.\n";
            } else {
                player.spendMoney(cost);
                buildingManager.getBarn().upgrade();
                player.gainExp(static_cast<int>(expReward * buildingManager.getResidence().getExpMultiplier()));
                std::cout << "\n*** BARN UPGRADED TO LEVEL " 
                          << buildingManager.getBarn().getLevel() << " ***\n";
                std::cout << "    Can now raise up to " 
                          << buildingManager.getBarn().getMaxAnimals() << " animals\n";
                std::cout << "    Gained " << expReward << " EXP!\n";
                upgraded = true;
            }
            break;
            
        case 4: // Greenhouse
            cost = buildingManager.getFarm().getUpgradeCost();
            expReward = buildingManager.getFarm().getRewardExp();
            if (cost < 0) {
                std::cout << "\nGreenhouse is already at MAX level!\n";
            } else if (player.getMoney() < cost) {
                std::cout << "\nNot enough money! You need " << cost << " Gold.\n";
            } else {
                player.spendMoney(cost);
                buildingManager.getFarm().upgrade();
                player.gainExp(static_cast<int>(expReward * buildingManager.getResidence().getExpMultiplier()));
                std::cout << "\n*** GREENHOUSE UPGRADED TO LEVEL " 
                          << buildingManager.getFarm().getLevel() << " ***\n";
                std::cout << "    Can now use up to " 
                          << buildingManager.getFarm().getMaxTiles() << " tiles\n";
                std::cout << "    Gained " << expReward << " EXP!\n";
                upgraded = true;
            }
            break;
            
        default:
            std::cout << "Invalid choice.\n";
            break;
        }
    }
}
