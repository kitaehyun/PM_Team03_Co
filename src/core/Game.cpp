#include "core/Game.h"

#include "entity/Crop.h"
#include "entity/CropData.h"
#include "world/FarmRegion.h"
#include "world/BarnRegion.h"
#include "world/StorageRegion.h"
#include "world/ResidenceRegion.h"

#include <cctype>
#include <filesystem>
#include <iostream>
#include <limits>

namespace {
constexpr const char* SaveFilePath = "saves/save.txt";

bool getPortalDirection(int x, int y, Direction& direction) {
    if (x == 8 && y == 0) {
        direction = Direction::North;
        return true;
    }

    if (x == 0 && y == 6) {
        direction = Direction::West;
        return true;
    }

    if (x == 8 && y == 12) {
        direction = Direction::South;
        return true;
    }

    if (x == 16 && y == 6) {
        direction = Direction::East;
        return true;
    }

    return false;
}

char displayTile(char tile) {
    switch (tile) {
    case 'C':
        return '.';
    case 'F':
        return '=';
    case 'P':
        return 'x';
    case 'W':
        return '~';
    case 'R':
        return '#';
    case 'H':
        return 'H';
    case 'S':
        return 'S';
    case 'M':
        return 'M';
    case 'B':
        return 'B';  // Barn
    case 'E':
        return 'E';  // Exit
    default:
        return tile;
    }
}
}

Game::Game() : running(true), currentLocation(CurrentLocation::MainWorld) {
    // 건축물 Region 생성
    farmRegion = new FarmRegion(gameState.getBuildingManager());
    barnRegion = new BarnRegion(gameState.getBuildingManager());
    storageRegion = new StorageRegion();
    residenceRegion = new ResidenceRegion();
}

Game::~Game() {
    delete farmRegion;
    delete barnRegion;
    delete storageRegion;
    delete residenceRegion;
}

void Game::run() {
    while (running) {
        displayCurrentMap();
        printMenu();

        char command = '\0';
        std::cout << "Command: ";
        if (!(std::cin >> command)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a command.\n\n";
            continue;
        }

        processCommand(static_cast<char>(std::tolower(static_cast<unsigned char>(command))));
        std::cout << '\n';
    }
}

void Game::printMenu() const {
    std::cout << "Commands\n";
    std::cout << "w/a/s/d - move | p - purify | t - till | g - plant potato\n";
    std::cout << "r - water crop | h - harvest crop | e or 3 - next day | v - sell potatoes\n";
    std::cout << "i - inventory | u or 6 - upgrade shop | m or 9 - map/status\n";
    std::cout << "7 - save | 8 - load | q or 0 - quit\n";
}

void Game::processCommand(char command) {
    Player& player = gameState.getPlayer();
    Region& region = gameState.getWorld().getCurrentRegion();

    // 건물을 관리하는 매니저를 gameState에서 불러옵니다.
    auto& bm = gameState.getBuildingManager();

    switch (command) {

    // 건축물 업그레이드 상점
    case 'u':
    case '6':
        gameState.getMarketplace().showBuildingUpgradeShop(player, bm);
        break;

    // 저장고 상호작용 (기존에 있던 기능 유지)
    case '2':
        bm.getStorage().interact(player);
        break;

    case 'w':
        movePlayer(0, -1);
        break;

    case 'a':
        movePlayer(-1, 0);
        break;

    case 's':
        movePlayer(0, 1);
        break;

    case 'd':
        movePlayer(1, 0);
        break;

    case 'p':
        if (region.purifyTile(player, player.getX(), player.getY())) {
            std::cout << "Purified this tile for 25 money.\n";
        } else {
            std::cout << "Cannot purify this tile. It must be polluted land and you need 25 money.\n";
        }
        break;

    case 't':
        if (currentLocation == CurrentLocation::FarmBuilding) {
            Region* farm = farmRegion;
            if (farm->tillTile(player, player.getX(), player.getY())) {
                std::cout << "Tilled this clean tile into a farm plot.\n";
            } else {
                std::cout << "Cannot till this tile. It must be clean land with no crop.\n";
            }
        } else {
            std::cout << "You can only till soil in the Farm building!\n";
        }
        break;

    case 'g':
        if (currentLocation == CurrentLocation::FarmBuilding) {
            // 작물 선택 메뉴
            std::cout << "\n=== Available Crops ===\n";
            const auto& cropTypes = getAllCropTypes();
            for (size_t i = 0; i < cropTypes.size(); ++i) {
                std::cout << (i+1) << ". " << cropTypes[i].name 
                          << " (" << cropTypes[i].growthTime << " days)"
                          << " (Unlock Lv." << cropTypes[i].unlockLevel << ")\n";
            }
            std::cout << "0. Cancel\n> ";
            
            int cropChoice;
            if (!(std::cin >> cropChoice)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                break;
            }
            
            if (cropChoice > 0 && cropChoice <= (int)cropTypes.size()) {
                const CropType& type = cropTypes[cropChoice - 1];
                
                if (player.getLevel() < type.unlockLevel) {
                    std::cout << "Requires level " << type.unlockLevel << "!\n";
                } else {
                    Crop* newCrop = new Crop(type);
                    if (farmRegion->plantCropAt(player.getX(), player.getY(), newCrop)) {
                        std::cout << "Planted " << type.name << " here.\n";
                    } else {
                        std::cout << "Cannot plant here. Need empty farm plot.\n";
                    }
                }
            }
        } else {
            std::cout << "You can only plant crops in the Farm building!\n";
        }
        break;

    case 'r':
        if (currentLocation == CurrentLocation::FarmBuilding) {
            Region* farm = farmRegion;
            if (farm->waterCropAt(player.getX(), player.getY())) {
                std::cout << "Watered the crop here.\n";
            } else {
                std::cout << "There is no crop here to water.\n";
            }
        } else {
            std::cout << "You can only water crops in the Farm building!\n";
        }
        break;

    case 'h':
        if (currentLocation == CurrentLocation::FarmBuilding) {
            Region* farm = farmRegion;
            if (farm->harvestCropAt(player.getX(), player.getY(), player)) {
                std::cout << "Harvested the crop here.\n";
            } else {
                std::cout << "There is no harvestable crop here.\n";
            }
        } else {
            std::cout << "You can only harvest crops in the Farm building!\n";
        }
        break;

    case 'e':
    case '3':
        gameState.getTimeManager().nextDay();
        gameState.update();
        std::cout << "A new day begins.\n";
        break;

    case 'v': {
        const Item* potatoes = player.getInventory().findItem("potato");
        if (potatoes == nullptr || potatoes->getQuantity() == 0) {
            std::cout << "No potatoes to sell.\n";
            break;
        }

        const int quantity = potatoes->getQuantity();
        if (gameState.getMarketplace().sell(player, "potato", quantity)) {
            std::cout << "Sold " << quantity << " potato(es) for "
                      << quantity * gameState.getMarketplace().getPrice("potato") << ".\n";
        } else {
            std::cout << "Could not sell potatoes.\n";
        }
        break;
    }

    case 'i':
        player.getInventory().print();
        break;

    case 'm':
    case '9':
        showFarmStatus();
        break;

    case '7':
        std::filesystem::create_directories("saves");
        if (saveManager.saveGame(gameState, SaveFilePath)) {
            std::cout << "Game saved to " << SaveFilePath << ".\n";
        } else {
            std::cout << "Failed to save game.\n";
        }
        break;

    case '8':
        if (saveManager.loadGame(gameState, SaveFilePath)) {
            std::cout << "Game loaded from " << SaveFilePath << ".\n";
        } else {
            std::cout << "Failed to load game. Save file may be missing or outdated.\n";
        }
        break;

    case 'q':
    case '0':
        running = false;
        std::cout << "Goodbye.\n";
        break;

    default:
        std::cout << "Unknown command.\n";
        break;
    }
}

void Game::movePlayer(int dx, int dy) {
    Player& player = gameState.getPlayer();
    
    // 현재 위치에 따라 다른 Region 사용
    Region* currentRegion = nullptr;
    switch (currentLocation) {
    case CurrentLocation::MainWorld:
        currentRegion = &gameState.getWorld().getCurrentRegion();
        break;
    case CurrentLocation::FarmBuilding:
        currentRegion = farmRegion;
        break;
    case CurrentLocation::BarnBuilding:
        currentRegion = barnRegion;
        break;
    case CurrentLocation::StorageBuilding:
        currentRegion = storageRegion;
        break;
    case CurrentLocation::ResidenceBuilding:
        currentRegion = residenceRegion;
        break;
    }
    
    if (!currentRegion) return;
    
    const int nextX = player.getX() + dx;
    const int nextY = player.getY() + dy;

    if (!currentRegion->isInside(nextX, nextY)) {
        std::cout << "You cannot leave the map from here.\n";
        return;
    }

    if (!currentRegion->canMoveTo(nextX, nextY)) {
        std::cout << "That tile is blocked.\n";
        return;
    }

    player.move(dx, dy);
    std::cout << "Moved to (" << player.getX() << ", " << player.getY() << ").\n";

    // 메인 월드에서는 방향 포탈과 건축물 포탈 체크
    if (currentLocation == CurrentLocation::MainWorld) {
        Direction direction = Direction::North;
        if (getPortalDirection(player.getX(), player.getY(), direction)) {
            checkPortal(direction);
        }
        checkBuildingPortal();
    } else {
        // 건축물 안에서는 Exit 포탈 체크
        checkExitPortal();
    }
}

void Game::checkPortal(Direction direction) {
    Player& player = gameState.getPlayer();
    World& world = gameState.getWorld();
    const int targetRegionIndex = world.getAdjacentRegionIndex(direction);
    if (targetRegionIndex < 0 || !world.canMoveRegion(direction)) {
        std::cout << "There is no region in that direction.\n";
        return;
    }

    std::cout << "Move to " << world.getRegionName(targetRegionIndex) << "? (y/n): ";
    char confirm = '\0';
    if (!(std::cin >> confirm)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Stayed in the current region.\n";
        return;
    }

    confirm = static_cast<char>(std::tolower(static_cast<unsigned char>(confirm)));
    if (confirm == 'y') {
        world.moveRegion(direction, player);
        std::cout << "Moved to " << world.getCurrentRegionName()
                  << " at (" << player.getX() << ", " << player.getY() << ").\n";
    } else {
        std::cout << "Stayed in the current region.\n";
    }
}

void Game::displayCurrentMap() const {
    const Player& player = gameState.getPlayer();
    
    // 현재 위치에 따라 Region 선택
    const Region* currentRegion = nullptr;
    std::string locationName;
    
    switch (currentLocation) {
    case CurrentLocation::MainWorld:
        currentRegion = &gameState.getWorld().getCurrentRegion();
        locationName = gameState.getWorld().getCurrentRegionName();
        break;
    case CurrentLocation::FarmBuilding:
        currentRegion = farmRegion;
        locationName = "Farm Building";
        break;
    case CurrentLocation::BarnBuilding:
        currentRegion = barnRegion;
        locationName = "Barn Building";
        break;
    case CurrentLocation::StorageBuilding:
        currentRegion = storageRegion;
        locationName = "Storage Building";
        break;
    case CurrentLocation::ResidenceBuilding:
        currentRegion = residenceRegion;
        locationName = "Residence Building";
        break;
    }
    
    if (!currentRegion) return;

    std::cout << "=== Apocalypse Farm Rebirth ===\n";
    std::cout << "Day: " << gameState.getTimeManager().getCurrentDay()
              << " | Location: " << locationName
              << " | Pos: (" << player.getX() << ", " << player.getY() << ")"
              << " | Level: " << player.getLevel()
              << " | Money: " << player.getMoney() << '\n';
    
    // 농장이면 작물 수 표시
    if (currentLocation == CurrentLocation::FarmBuilding) {
        const FarmRegion* farm = static_cast<const FarmRegion*>(currentRegion);
        std::cout << "Crops: " << farm->getCurrentCropCount() 
                  << "/" << farm->getMaxCropCount() << '\n';
    }
    
    // 축사면 동물 수 표시
    if (currentLocation == CurrentLocation::BarnBuilding) {
        const Barn& barn = gameState.getBuildingManager().getBarn();
        std::cout << "Animals: " << barn.getCurrentAnimalCount() 
                  << "/" << barn.getMaxAnimals() << '\n';
    }

    for (int y = 0; y < Region::Height; ++y) {
        for (int x = 0; x < Region::Width; ++x) {
            if (player.getX() == x && player.getY() == y) {
                std::cout << '@';
                continue;
            }

            const Crop* crop = currentRegion->getCropAt(x, y);
            if (crop != nullptr) {
                if (crop->isWatered() && !crop->isHarvestable()) {
                    std::cout << 'o';
                    continue;
                }

                std::cout << (crop->isHarvestable() ? '*' : '+');
                continue;
            }

            std::cout << displayTile(currentRegion->getTile(x, y));
        }
        std::cout << '\n';
    }

    std::cout << "Legend: @ player, . clean, = farm, x polluted, ~ water, # ruin, H home, S storage, M farm, B barn, E exit, + crop, o watered crop, * ready\n";
}

void Game::showFarmStatus() const {
    const Player& player = gameState.getPlayer();
    const World& world = gameState.getWorld();
    const Region& region = world.getCurrentRegion();

    displayCurrentMap();
    std::cout << "Farm Status\n";
    std::cout << "Day: " << gameState.getTimeManager().getCurrentDay() << '\n';
    std::cout << "Region: " << world.getCurrentRegionIndex()
              << " (" << world.getCurrentRegionName() << ")\n";
    std::cout << "Position: (" << player.getX() << ", " << player.getY() << ")\n";
    std::cout << "Level: " << player.getLevel() << '\n';
    std::cout << "Exp: " << player.getExp() << '\n';
    std::cout << "Money: " << player.getMoney() << '\n';
    std::cout << "Crops: " << region.getCrops().size() << '\n';

    if (region.getCrops().empty()) {
        std::cout << "- No crops planted.\n";
    } else {
        for (const auto& pair : region.getCrops()) {
            const Crop* crop = pair.second;
            if (crop == nullptr) {
                continue;
            }

            std::cout << "- " << crop->getName()
                      << " at " << pair.first
                      << " growth " << crop->getCurrentGrowth()
                      << "/" << crop->getGrowthTime()
                      << ", watered: " << (crop->isWatered() ? "yes" : "no")
                      << '\n';
        }
    }

    std::cout << "Inventory:\n";
    player.getInventory().print();
    gameState.getMarketplace().printPrices();
}

void Game::checkBuildingPortal() {
    Player& player = gameState.getPlayer();
    Region& region = gameState.getWorld().getCurrentRegion();
    
    char tile = region.getTile(player.getX(), player.getY());
    
    std::string buildingName;
    CurrentLocation targetLocation = CurrentLocation::MainWorld;
    Region* targetRegion = nullptr;
    
    if (tile == 'H') {
        buildingName = "Residence";
        targetLocation = CurrentLocation::ResidenceBuilding;
        targetRegion = residenceRegion;
    } else if (tile == 'S') {
        buildingName = "Storage";
        targetLocation = CurrentLocation::StorageBuilding;
        targetRegion = storageRegion;
    } else if (tile == 'M') {
        buildingName = "Farm";
        targetLocation = CurrentLocation::FarmBuilding;
        targetRegion = farmRegion;
    } else if (tile == 'B') {
        buildingName = "Barn";
        targetLocation = CurrentLocation::BarnBuilding;
        targetRegion = barnRegion;
    } else {
        return; // 건축물 타일이 아님
    }
    
    std::cout << "Enter " << buildingName << "? (y/n): ";
    char confirm = '\0';
    if (!(std::cin >> confirm)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }
    
    confirm = static_cast<char>(std::tolower(static_cast<unsigned char>(confirm)));
    if (confirm == 'y' && targetRegion) {
        currentLocation = targetLocation;
        player.setPosition(8, 6); // 건축물 내부 중앙
        std::cout << "Entered " << buildingName << "!\n";
        
        // 저장고나 축사면 메뉴 표시
        if (targetLocation == CurrentLocation::StorageBuilding) {
            gameState.getBuildingManager().getStorage().interact(player);
        } else if (targetLocation == CurrentLocation::BarnBuilding) {
            barnRegion->showAnimalMenu(player, gameState.getBuildingManager());
        }
    }
}

void Game::checkExitPortal() {
    Player& player = gameState.getPlayer();
    
    // 현재 Region 가져오기
    Region* currentRegion = nullptr;
    switch (currentLocation) {
    case CurrentLocation::FarmBuilding:
        currentRegion = farmRegion;
        break;
    case CurrentLocation::BarnBuilding:
        currentRegion = barnRegion;
        break;
    case CurrentLocation::StorageBuilding:
        currentRegion = storageRegion;
        break;
    case CurrentLocation::ResidenceBuilding:
        currentRegion = residenceRegion;
        break;
    default:
        return;
    }
    
    if (!currentRegion) return;
    
    char tile = currentRegion->getTile(player.getX(), player.getY());
    
    if (tile == 'E') {
        std::cout << "Exit to main area? (y/n): ";
        char confirm = '\0';
        if (!(std::cin >> confirm)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return;
        }
        
        confirm = static_cast<char>(std::tolower(static_cast<unsigned char>(confirm)));
        if (confirm == 'y') {
            currentLocation = CurrentLocation::MainWorld;
            player.setPosition(8, 6); // 메인 허브 중앙
            std::cout << "Returned to main area!\n";
        }
    }
}
