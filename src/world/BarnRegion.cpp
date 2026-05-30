#include "world/BarnRegion.h"
#include "entity/Livestock.h"
#include "entity/LivestockData.h"
#include "player/Player.h"
#include <iostream>

namespace {
constexpr int ProductCollectionExp = 8;
}

BarnRegion::BarnRegion(BuildingManager& bm) 
    : Region("Barn"), buildingManager(bm) {
    tiles = createBarnTiles();
}

std::vector<std::string> BarnRegion::createBarnTiles() {
    return {
        "WWWWWWWWWWWWWWWWW",
        "WCCCCCCCCCCCCCCEW",  // E = Exit portal
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WWWWWWWWWWWWWWWWW",
    };
}

void BarnRegion::showAnimalMenu(Player& player, BuildingManager& buildingManager) {
    Barn& barn = buildingManager.getBarn();
    
    while (true) {
        std::cout << "\n========== BARN MENU ==========\n";
        std::cout << "Animals: " << barn.getCurrentAnimalCount() 
                  << "/" << barn.getMaxAnimals() << "\n\n";
        
        std::cout << "1. Buy Animal\n";
        std::cout << "2. View Animals\n";
        std::cout << "3. Collect Products\n";
        std::cout << "4. Remove Animal\n";
        std::cout << "5. Remove Dead Animals\n";
        std::cout << "0. Exit\n";
        std::cout << "================================\n";
        std::cout << "> ";
        
        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        
        if (choice == 0) break;
        
        if (choice == 1) {
            // 동물 구매 메뉴
            std::cout << "\n=== Available Animals ===\n";
            const auto& types = getAllLivestockTypes();
            for (size_t i = 0; i < types.size(); ++i) {
                std::cout << (i+1) << ". " << types[i].name 
                          << " - " << types[i].price << " Gold"
                          << " (Unlock Lv." << types[i].unlockLevel << ")\n";
            }
            std::cout << "0. Cancel\n> ";
            
            int animalChoice;
            std::cin >> animalChoice;
            
            if (animalChoice > 0 && animalChoice <= (int)types.size()) {
                const LivestockType& type = types[animalChoice - 1];
                
                if (player.getLevel() < type.unlockLevel) {
                    std::cout << "Requires level " << type.unlockLevel << "!\n";
                } else if (player.getMoney() < type.price) {
                    std::cout << "Not enough money!\n";
                } else if (!barn.canAddAnimal()) {
                    std::cout << "Barn is full! Upgrade barn first.\n";
                } else {
                    player.spendMoney(type.price);
                    Livestock* newAnimal = new Livestock(type);
                    barn.addAnimal(newAnimal);
                    std::cout << "Purchased " << type.name << "!\n";
                }
            }
            
        } else if (choice == 2) {
            // 동물 목록 보기
            std::cout << "\n=== Your Animals ===\n";
            const auto& animals = barn.getAnimals();
            if (animals.empty()) {
                std::cout << "No animals yet.\n";
            } else {
                for (size_t i = 0; i < animals.size(); ++i) {
                    const Livestock* animal = animals[i];
                    if (animal) {
                        std::cout << (i+1) << ". " << animal->getName();
                        if (animal->isDead()) {
                            std::cout << " [DEAD]";
                        } else if (animal->isReadyToCollect()) {
                            std::cout << " [READY]";
                        } else {
                            std::cout << " (" << animal->getDaysSinceLastCollection() 
                                      << "/" << animal->getProductionTime() << " days)";
                        }
                        std::cout << "\n";
                    }
                }
            }
            
        } else if (choice == 3) {
            // 생산품 수거
            int collected = 0;
            int skipped = 0;
            int gainedExp = 0;
            for (auto* animal : barn.getAnimals()) {
                if (animal && animal->isReadyToCollect()) {
                    Item expectedProduct(animal->getProductName(), 1, static_cast<int>(animal->getPrice() * 0.2));
                    if (!player.getInventory().canAddItem(expectedProduct)) {
                        skipped++;
                        continue;
                    }

                    Item product = animal->collect();
                    if (product.getQuantity() > 0 && player.getInventory().addItem(product)) {
                        collected++;
                        gainedExp += buildingManager.applyResidenceExpBonus(ProductCollectionExp);
                    }
                }
            }
            std::cout << "Collected " << collected << " products!\n";
            if (gainedExp > 0) {
                player.gainExp(gainedExp);
                std::cout << "Gained " << gainedExp << " EXP!\n";
            }
            if (skipped > 0) {
                std::cout << skipped << " products were left uncollected because inventory is full.\n";
            }
        } else if (choice == 4) {
            auto& animals = barn.getAnimals();
            if (animals.empty()) {
                std::cout << "No animals to remove.\n";
                continue;
            }

            std::cout << "\n=== Select Animal to Remove ===\n";
            for (size_t i = 0; i < animals.size(); ++i) {
                const Livestock* animal = animals[i];
                if (animal) {
                    std::cout << (i + 1) << ". " << animal->getName();
                    if (animal->isDead()) {
                        std::cout << " [DEAD]";
                    } else if (animal->isReadyToCollect()) {
                        std::cout << " [READY]";
                    } else {
                        std::cout << " (" << animal->getDaysSinceLastCollection()
                                  << "/" << animal->getProductionTime() << " days)";
                    }
                    std::cout << "\n";
                }
            }
            std::cout << "0. Cancel\n> ";

            int animalChoice = 0;
            if (!(std::cin >> animalChoice)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid input.\n";
                continue;
            }

            if (animalChoice == 0) {
                continue;
            }

            if (animalChoice < 1 || animalChoice > static_cast<int>(animals.size())) {
                std::cout << "Invalid animal number.\n";
                continue;
            }

            const std::string removedName = animals[static_cast<std::size_t>(animalChoice - 1)] == nullptr
                                                ? "Unknown"
                                                : animals[static_cast<std::size_t>(animalChoice - 1)]->getName();
            if (barn.removeAnimalAt(static_cast<std::size_t>(animalChoice - 1))) {
                std::cout << "Removed " << removedName << " from the Barn.\n";
            } else {
                std::cout << "Could not remove animal.\n";
            }
        } else if (choice == 5) {
            const int removedCount = barn.removeDeadAnimals();
            if (removedCount > 0) {
                std::cout << "Removed " << removedCount << " dead animals from the Barn.\n";
            } else {
                std::cout << "No dead animals to remove.\n";
            }
        }
    }
}
