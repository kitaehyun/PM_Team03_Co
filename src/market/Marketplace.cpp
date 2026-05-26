#include "market/Marketplace.h"

#include "item/Item.h"
#include "item/ItemDatabase.h"
#include "player/Player.h"
#include "entity/BuildingManager.h"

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
        
        // 농장 정보
        std::cout << "\n4. Farm (Level " << buildingManager.getFarm().getLevel() << "/3)\n";
        int farmCost = buildingManager.getFarm().getUpgradeCost();
        if (farmCost > 0) {
            std::cout << "   -> Upgrade Cost: " << farmCost << " Gold\n";
            std::cout << "   -> Reward: " << buildingManager.getFarm().getRewardExp() << " EXP\n";
            std::cout << "   -> Benefit: Farmable Tiles " 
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
            
        case 4: // Farm
            cost = buildingManager.getFarm().getUpgradeCost();
            expReward = buildingManager.getFarm().getRewardExp();
            if (cost < 0) {
                std::cout << "\nFarm is already at MAX level!\n";
            } else if (player.getMoney() < cost) {
                std::cout << "\nNot enough money! You need " << cost << " Gold.\n";
            } else {
                player.spendMoney(cost);
                buildingManager.getFarm().upgrade();
                player.gainExp(static_cast<int>(expReward * buildingManager.getResidence().getExpMultiplier()));
                std::cout << "\n*** FARM UPGRADED TO LEVEL " 
                          << buildingManager.getFarm().getLevel() << " ***\n";
                std::cout << "    Can now farm up to " 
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
