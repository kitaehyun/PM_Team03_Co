#include "core/Game.h"

#include "entity/Crop.h"
#include "entity/CropData.h"
#include "entity/Livestock.h"
#include "entity/LivestockData.h"

#include <cctype>
#include <filesystem>
#include <iostream>
#include <limits>

namespace {
constexpr const char* SaveFilePath = "saves/save.txt";

char displayTile(char tile) {
    switch (tile) {
    case 'C': return '.';
    case 'F': return '=';
    case 'P': return 'x';
    case 'W': return '~';
    case 'R': return '#';
    case 'H': return 'H';
    case 'L': return 'L';  // 축사
    default:  return tile;
    }
}
}

Game::Game() : running(true) {}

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
    std::cout << "=== Commands ===\n";
    std::cout << "[Move]      w/a/s/d - move\n";
    std::cout << "[Farm]      p - purify | t - till | r - water crop | h - harvest crop\n";
    std::cout << "[Plant]     1 - 형광무 | 2 - 잿빛옥수수 | 3 - 야광버섯 | 4 - 먼지밀\n";
    std::cout << "            5 - 튼튼콩 | 6 - 황동당근 | 7 - 쪽빛베리 | 8 - 수정사탕수수 | 9 - 오로라난초\n";
    std::cout << "[Livestock] b - build pen | c - collect product\n";
    std::cout << "[Etc]       x - shop | k - convert to seed | e - next day | v - sell item | i - inventory | m - status\n";
    std::cout << "            f - save | l - load | q - quit\n";
}

void Game::processCommand(char command) {
    Player& player = gameState.getPlayer();
    Region& region = gameState.getWorld().getCurrentRegion();

    switch (command) {
    case 'w': movePlayer(0, -1); break;
    case 'a': movePlayer(-1, 0); break;
    case 's': movePlayer(0, 1);  break;
    case 'd': movePlayer(1, 0);  break;

    case 'p':
        if (region.purifyTile(player, player.getX(), player.getY())) {
            std::cout << "Purified this tile for 25 money. Pollution: "
                      << region.getPollutionLevel() << "\n";
        } else {
            std::cout << "Cannot purify. Must be polluted tile (x) and have 25 money.\n";
        }
        break;

    case 't':
        if (region.tillTile(player, player.getX(), player.getY())) {
            std::cout << "Tilled this clean tile into a farm plot.\n";
        } else {
            std::cout << "Cannot till. Must be clean tile (.) with no crop.\n";
        }
        break;

    // 작물 심기 (1~9번)
    case '1': plantCrop(0); break;
    case '2': plantCrop(1); break;
    case '3': plantCrop(2); break;
    case '4': plantCrop(3); break;
    case '5': plantCrop(4); break;
    case '6': plantCrop(5); break;
    case '7': plantCrop(6); break;
    case '8': plantCrop(7); break;
    case '9': plantCrop(8); break;

    case 'r':
        if (region.waterCropAt(player.getX(), player.getY())) {
            std::cout << "Watered the crop here.\n";
        } else {
            std::cout << "No crop here to water.\n";
        }
        break;

    case 'h':
        if (region.harvestCropAt(player.getX(), player.getY(), player)) {
            std::cout << "Harvested the crop!\n";
        } else {
            std::cout << "No harvestable crop here.\n";
        }
        break;

    // 축사 건설
    case 'b':
        if (region.buildLivestockPen(player, player.getX(), player.getY())) {
            std::cout << "Built a livestock pen here for 100 money.\n";
        } else {
            std::cout << "Cannot build pen. Must be clean tile (.) and have 100 money.\n";
        }
        break;
    

    case 'x':
    buyFromShop();
    break;

    case 'k':
    convertToSeed();
    break;



    // 생산품 수거
    case 'c':
        if (region.collectLivestockAt(player.getX(), player.getY(), player)) {
            std::cout << "Collected product from livestock!\n";
        } else {
            const Livestock* ls = region.getLivestockAt(player.getX(), player.getY());
            if (ls == nullptr) {
                std::cout << "No livestock here.\n";
            } else if (ls->isDead()) {
                std::cout << "This livestock is dead.\n";
            } else {
                std::cout << "Not ready yet. ("
                          << ls->getDaysSinceLastCollection()
                          << "/" << ls->getProductionTime() << " days)\n";
            }
        }
        break;

    case 'e':
    gameState.getTimeManager().nextDay();
    gameState.update();
    std::cout << "A new day begins. (Day "
              << gameState.getTimeManager().getCurrentDay() << ")\n";
    std::cout << "Pollution level: " << region.getPollutionLevel() << "\n";
    // 랜덤 이벤트 메시지 출력
    if (!gameState.getLastEvent().empty()) {
        std::cout << "\n⚠️  " << gameState.getLastEvent() << "\n";
    }
    break;


    case 'v':
        sellItem();
        break;

    case 'i':
        player.getInventory().print();
        break;

    case 'm':
        showFarmStatus();
        break;

    case 'f':  // F5 save (터미널에서 f로 처리)
        std::filesystem::create_directories("saves");
        if (saveManager.saveGame(gameState, SaveFilePath)) {
            std::cout << "Game saved.\n";
        } else {
            std::cout << "Failed to save game.\n";
        }
        break;

    case 'l':  // F8 load (터미널에서 l로 처리)
        if (saveManager.loadGame(gameState, SaveFilePath)) {
            std::cout << "Game loaded.\n";
        } else {
            std::cout << "Failed to load game.\n";
        }
        break;

    case 'q':
        running = false;
        std::cout << "Goodbye.\n";
        break;

    default:
        std::cout << "Unknown command.\n";
        break;
    }
}
void Game::plantCrop(int cropIndex) {
    Player& player = gameState.getPlayer();
    Region& region = gameState.getWorld().getCurrentRegion();
    const auto& cropTypes = getAllCropTypes();

    if (cropIndex < 0 || cropIndex >= static_cast<int>(cropTypes.size())) {
        std::cout << "Invalid crop index.\n";
        return;
    }

    const CropType& ct = cropTypes[static_cast<std::size_t>(cropIndex)];

    // 해금 레벨 체크
    if (player.getLevel() < ct.unlockLevel) {
        std::cout << ct.name << " is locked. Required level: " << ct.unlockLevel << "\n";
        return;
    }

    // 오염도 체크
    if (region.getPollutionLevel() > ct.maxPollution) {
        std::cout << ct.name << " cannot grow here. Pollution too high ("
                  << region.getPollutionLevel() << " > " << ct.maxPollution << ").\n";
        return;
    }

    // 인벤토리에 씨앗/모종 있는지 체크
    std::string seedName = ct.name + ct.seedType;
    if (!player.getInventory().hasItem(seedName, 1)) {
        std::cout << seedName << " not found in inventory. Buy it from the shop first!\n";
        return;
    }

    // 씨앗/모종 소비
    player.getInventory().removeItem(seedName, 1);

    if (region.plantCropAt(player.getX(), player.getY(), new Crop(ct))) {
        std::cout << "Planted " << ct.name << " here. (" << seedName << " used)\n";
        std::cout << "Growth: " << ct.growthTime << " days | "
                  << "Base price: " << ct.basePrice << "\n";
    } else {
        // 심기 실패 시 씨앗 반환
        player.getInventory().addItem(Item(seedName, 1, static_cast<int>(ct.basePrice * 0.5)));
        std::cout << "Cannot plant here. Must be a farm plot (=) with no crop.\n";
    }
}




void Game::sellItem() {
    Player& player = gameState.getPlayer();
    const auto& itemMap = player.getInventory().getItemMap();

    if (itemMap.empty()) {
        std::cout << "Inventory is empty.\n";
        return;
    }

    // 번호 목록 출력
    std::cout << "=== Sell Items ===\n";
    std::vector<std::string> itemNames;
    int index = 1;
    for (const auto& pair : itemMap) {
        std::cout << index++ << ". " << pair.second.getName()
                  << " x" << pair.second.getQuantity()
                  << " (price: " << pair.second.getBasePrice() << " each)\n";
        itemNames.push_back(pair.first);
    }
    std::cout << "0. Cancel\n";
    std::cout << "Choose item number: ";

    int choice = 0;
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }
    // 번호 입력 후 버퍼 비우기
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice == 0) {
        std::cout << "Cancelled.\n";
        return;
    }

    if (choice < 1 || choice > static_cast<int>(itemNames.size())) {
        std::cout << "Invalid choice.\n";
        return;
    }

    const std::string& selectedName = itemNames[static_cast<std::size_t>(choice - 1)];
    const Item* found = player.getInventory().findItem(selectedName);
    if (found == nullptr) {
        std::cout << "Item not found.\n";
        return;
    }

    std::cout << "How many? (max " << found->getQuantity() << "): ";
    int qty = 0;
    if (!(std::cin >> qty) || qty <= 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }
    // 수량 입력 후 버퍼 비우기
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    int totalPrice = found->getBasePrice() * qty;
    if (gameState.getMarketplace().sell(player, selectedName, qty)) {
        std::cout << "Sold " << qty << "x " << selectedName
                  << " for " << totalPrice << " money.\n";
    } else {
        std::cout << "Could not sell. Check quantity.\n";
    }
}



void Game::movePlayer(int dx, int dy) {
    Player& player = gameState.getPlayer();
    const Region& region = gameState.getWorld().getCurrentRegion();
    const int nextX = player.getX() + dx;
    const int nextY = player.getY() + dy;

    if (!region.isInside(nextX, nextY)) {
        std::cout << "You cannot leave the map from here.\n";
        return;
    }

    if (!region.canMoveTo(nextX, nextY)) {
        std::cout << "That tile is blocked.\n";
        return;
    }

    player.move(dx, dy);
    std::cout << "Moved to (" << player.getX() << ", " << player.getY() << ").\n";
    checkPortal();
}

void Game::checkPortal() {
    Player& player = gameState.getPlayer();
    World& world = gameState.getWorld();
    const Portal* portal = world.findPortalAt(player.getX(), player.getY());
    if (portal == nullptr) return;

    std::cout << "Move to " << world.getRegionName(portal->toRegion) << "? (y/n): ";
    char confirm = '\0';
    if (!(std::cin >> confirm)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Stayed in the current region.\n";
        return;
    }

    confirm = static_cast<char>(std::tolower(static_cast<unsigned char>(confirm)));
    if (confirm == 'y') {
        world.moveThroughPortal(*portal, player);
        std::cout << "Moved to " << world.getCurrentRegionName()
                  << " at (" << player.getX() << ", " << player.getY() << ").\n";
    } else {
        std::cout << "Stayed in the current region.\n";
    }
}

void Game::displayCurrentMap() const {
    const Player& player = gameState.getPlayer();
    const World& world = gameState.getWorld();
    const Region& region = world.getCurrentRegion();

    std::cout << "=== Apocalypse Farm Rebirth ===\n";
    std::cout << "Day: " << gameState.getTimeManager().getCurrentDay()
              << " | Map: " << (world.getCurrentRegionIndex() + 1)
              << " (" << world.getCurrentRegionName() << ")"
              << " | Pos: (" << player.getX() << ", " << player.getY() << ")"
              << " | Lv: " << player.getLevel()
              << " | EXP: " << player.getExp()
              << " | Money: " << player.getMoney()
              << " | Pollution: " << region.getPollutionLevel() << "\n";

    for (int y = 0; y < Region::Height; ++y) {
        for (int x = 0; x < Region::Width; ++x) {
            if (player.getX() == x && player.getY() == y) {
                std::cout << '@';
                continue;
            }

            // 가축 표시
            const Livestock* livestock = region.getLivestockAt(x, y);
            if (livestock != nullptr) {
                std::cout << (livestock->isDead() ? 'X' : (livestock->isReadyToCollect() ? 'A' : 'l'));
                continue;
            }

            // 작물 표시
            const Crop* crop = region.getCropAt(x, y);
            if (crop != nullptr) {
                if (crop->isContaminated()) {
                    std::cout << '!';  // 오염된 작물
                } else {
                    std::cout << (crop->isHarvestable() ? '*' : '+');
                }
                continue;
            }

            std::cout << displayTile(region.getTile(x, y));
        }
        std::cout << '\n';
    }

    std::cout << "Legend: @ player | . clean | = farm | x polluted | ~ water | # ruin\n";
    std::cout << "        L pen | l livestock | A ready | X dead | + crop | * harvest | ! contaminated\n";
}

void Game::showFarmStatus() const {
    const Player& player = gameState.getPlayer();
    const World& world = gameState.getWorld();
    const Region& region = world.getCurrentRegion();

    displayCurrentMap();
    std::cout << "\n=== Farm Status ===\n";
    std::cout << "Day: "      << gameState.getTimeManager().getCurrentDay() << "\n";
    std::cout << "Map: "      << (world.getCurrentRegionIndex() + 1)
                              << " (" << world.getCurrentRegionName() << ")\n";
    std::cout << "Position: (" << player.getX() << ", " << player.getY() << ")\n";
    std::cout << "Level: "    << player.getLevel() << "\n";
    std::cout << "Exp: "      << player.getExp() << "\n";
    std::cout << "Money: "    << player.getMoney() << "\n";
    std::cout << "Pollution: " << region.getPollutionLevel() << "/100\n";

    // 작물 현황
    std::cout << "\n--- Crops (" << region.getCrops().size() << ") ---\n";
    if (region.getCrops().empty()) {
        std::cout << "No crops planted.\n";
    } else {
        for (const auto& pair : region.getCrops()) {
            const Crop* crop = pair.second;
            if (crop == nullptr) continue;
            std::cout << "- [" << pair.first << "] " << crop->getName()
                      << " | Growth: " << crop->getCurrentGrowth()
                      << "/" << crop->getGrowthTime()
                      << " | Watered: " << (crop->isWatered() ? "Yes" : "No")
                      << (crop->isContaminated() ? " [CONTAMINATED]" : "")
                      << (crop->isHarvestable() ? " [READY]" : "")
                      << "\n";
        }
    }

    // 가축 현황
    std::cout << "\n--- Livestock (" << region.getLivestocks().size() << ") ---\n";
    if (region.getLivestocks().empty()) {
        std::cout << "No livestock.\n";
    } else {
        for (const auto& pair : region.getLivestocks()) {
            const Livestock* ls = pair.second;
            if (ls == nullptr) continue;
            std::cout << "- [" << pair.first << "] " << ls->getName()
                      << " | Product: " << ls->getProductName()
                      << " | Progress: " << ls->getDaysSinceLastCollection()
                      << "/" << ls->getProductionTime() << " days"
                      << (ls->isDead() ? " [DEAD]" : "")
                      << (ls->isReadyToCollect() ? " [READY]" : "")
                      << "\n";
        }
    }

    std::cout << "\n--- Inventory ---\n";
    player.getInventory().print();
    gameState.getMarketplace().printPrices();
}

void Game::buyFromShop() {
    Player& player = gameState.getPlayer();
    Region& region = gameState.getWorld().getCurrentRegion();

    std::cout << "=== Shop ===\n";
    std::cout << "1. Buy Crop Seed/Seedling\n";
    std::cout << "2. Buy Livestock\n";
    std::cout << "0. Exit\n";
    std::cout << "Choose: ";

    int choice = 0;
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice == 0) {
        std::cout << "Exited shop.\n";
        return;
    }

    if (choice == 1) {
        buyCropSeed();
    } else if (choice == 2) {
        buyLivestock();
    } else {
        std::cout << "Invalid choice.\n";
    }
}


void Game::buyCropSeed() {
    Player& player = gameState.getPlayer();
    Region& region = gameState.getWorld().getCurrentRegion();
    const auto& cropTypes = getAllCropTypes();

    std::cout << "=== Crop Seeds/Seedlings ===\n";
    for (int i = 0; i < static_cast<int>(cropTypes.size()); ++i) {
        const CropType& ct = cropTypes[static_cast<std::size_t>(i)];
        bool locked = player.getLevel() < ct.unlockLevel;
        bool polluted = region.getPollutionLevel() > ct.maxPollution;

        int seedPrice = static_cast<int>(ct.basePrice * 0.5);

        std::cout << (i + 1) << ". " << ct.name
                  << " | Price: " << seedPrice
                  << " | Growth: " << ct.growthTime << " days"
                  << " | Max pollution: " << ct.maxPollution;

        if (locked) {
            std::cout << " [LOCKED: Lv." << ct.unlockLevel << " required]";
        } else if (polluted) {
            std::cout << " [CANNOT GROW: pollution too high]";
        }
        std::cout << "\n";
    }
    std::cout << "0. Back\n";
    std::cout << "Choose: ";

    int choice = 0;
    if (!(std::cin >> choice) || choice == 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice < 1 || choice > static_cast<int>(cropTypes.size())) {
        std::cout << "Invalid choice.\n";
        return;
    }

    const CropType& ct = cropTypes[static_cast<std::size_t>(choice - 1)];

    if (player.getLevel() < ct.unlockLevel) {
        std::cout << ct.name << " is locked. Required level: " << ct.unlockLevel << "\n";
        return;
    }

    if (region.getPollutionLevel() > ct.maxPollution) {
        std::cout << ct.name << " cannot grow here. Pollution too high.\n";
        return;
    }

    int seedPrice = static_cast<int>(ct.basePrice * 0.5);

    std::cout << "How many? : ";
    int qty = 0;
    if (!(std::cin >> qty) || qty <= 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    int totalPrice = seedPrice * qty;
    if (!player.spendMoney(totalPrice)) {
        std::cout << "Not enough money. Need " << totalPrice << " money.\n";
        return;
    }

    std::string seedName = ct.name + ct.seedType;
    player.getInventory().addItem(Item(seedName, qty, seedPrice));
    std::cout << "Bought " << qty << "x " << seedName
              << " for " << totalPrice << " money!\n";
}


void Game::buyLivestock() {
    Player& player = gameState.getPlayer();
    Region& region = gameState.getWorld().getCurrentRegion();
    const auto& livestockTypes = getAllLivestockTypes();

    // 현재 위치가 축사 타일인지 확인
    if (region.getTile(player.getX(), player.getY()) != 'L') {
        std::cout << "You must stand on a livestock pen (L) to buy livestock.\n";
        return;
    }

    if (region.hasLivestockAt(player.getX(), player.getY())) {
        std::cout << "This pen already has livestock.\n";
        return;
    }

    // 구매 가능한 가축 목록 출력
    std::cout << "=== Available Livestock ===\n";
    for (int i = 0; i < static_cast<int>(livestockTypes.size()); ++i) {
        const LivestockType& lt = livestockTypes[static_cast<std::size_t>(i)];
        bool locked = player.getLevel() < lt.unlockLevel;
        bool polluted = region.getPollutionLevel() > lt.maxPollution;

        std::cout << (i + 1) << ". " << lt.name
                  << " | Price: " << lt.price
                  << " | Product: " << lt.product
                  << " (every " << lt.productionTime << " days)"
                  << " | Max pollution: " << lt.maxPollution;

        if (locked) {
            std::cout << " [LOCKED: Lv." << lt.unlockLevel << " required]";
        } else if (polluted) {
            std::cout << " [CANNOT SURVIVE: pollution too high]";
        }
        std::cout << "\n";
    }
    std::cout << "0. Cancel\n";
    std::cout << "Choose: ";

    int choice = 0;
    if (!(std::cin >> choice) || choice == 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }

    if (choice < 1 || choice > static_cast<int>(livestockTypes.size())) {
        std::cout << "Invalid choice.\n";
        return;
    }

    const LivestockType& lt = livestockTypes[static_cast<std::size_t>(choice - 1)];

    if (player.getLevel() < lt.unlockLevel) {
        std::cout << lt.name << " is locked. Required level: " << lt.unlockLevel << "\n";
        return;
    }

    if (region.getPollutionLevel() > lt.maxPollution) {
        std::cout << lt.name << " cannot survive here. Pollution too high.\n";
        return;
    }

    if (!player.spendMoney(lt.price)) {
        std::cout << "Not enough money. Need " << lt.price << " money.\n";
        return;
    }

    region.placeLivestockAt(player.getX(), player.getY(), new Livestock(lt));
    std::cout << "Bought " << lt.name << " for " << lt.price << " money!\n";
}

void Game::convertToSeed() {
    Player& player = gameState.getPlayer();
    const auto& itemMap = player.getInventory().getItemMap();

    // 인벤토리에서 수확한 작물만 필터링 ([S], [A], [B], [C] 접두사가 있는 것)
    std::vector<std::string> cropItemNames;
    for (const auto& pair : itemMap) {
        const std::string& itemName = pair.first;
        if (itemName.size() > 3 &&
            itemName[0] == '[' && itemName[2] == ']') {
            cropItemNames.push_back(itemName);
        }
    }

    if (cropItemNames.empty()) {
        std::cout << "No harvested crops in inventory to convert.\n";
        return;
    }

    // 목록 출력
    std::cout << "=== Convert Crop to Seed/Seedling ===\n";
    for (int i = 0; i < static_cast<int>(cropItemNames.size()); ++i) {
        const std::string& itemName = cropItemNames[static_cast<std::size_t>(i)];
        const Item* item = player.getInventory().findItem(itemName);
        if (item == nullptr) continue;

        // 등급 파싱
        char grade = itemName[1];  // S, A, B, C
        int seedCount = 0;
        switch (grade) {
            case 'S': seedCount = 4; break;
            case 'A': seedCount = 3; break;
            case 'B': seedCount = 2; break;
            case 'C': seedCount = 1; break;
            default:  seedCount = 1; break;
        }

        // 작물 이름 추출 ([X] 제거)
        std::string cropName = itemName.substr(3);
        const CropType* ct = findCropType(cropName);
        std::string seedName = (ct != nullptr) ? (ct->name + ct->seedType) : (cropName + "씨앗");

        std::cout << (i + 1) << ". " << itemName
                  << " x" << item->getQuantity()
                  << " → " << seedName << " x" << seedCount << " (per crop)\n";
    }
    std::cout << "0. Cancel\n";
    std::cout << "Choose: ";

    int choice = 0;
    if (!(std::cin >> choice) || choice == 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice < 1 || choice > static_cast<int>(cropItemNames.size())) {
        std::cout << "Invalid choice.\n";
        return;
    }

    const std::string& selectedName = cropItemNames[static_cast<std::size_t>(choice - 1)];
    const Item* selected = player.getInventory().findItem(selectedName);
    if (selected == nullptr) {
        std::cout << "Item not found.\n";
        return;
    }

    std::cout << "How many? (max " << selected->getQuantity() << "): ";
    int qty = 0;
    if (!(std::cin >> qty) || qty <= 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (qty > selected->getQuantity()) {
        std::cout << "Not enough items.\n";
        return;
    }

    // 등급 파싱 및 씨앗 개수 계산
    char grade = selectedName[1];
    int seedCount = 0;
    switch (grade) {
        case 'S': seedCount = 4; break;
        case 'A': seedCount = 3; break;
        case 'B': seedCount = 2; break;
        case 'C': seedCount = 1; break;
        default:  seedCount = 1; break;
    }

    std::string cropName = selectedName.substr(3);
    const CropType* ct = findCropType(cropName);
    if (ct == nullptr) {
        std::cout << "Cannot find crop data.\n";
        return;
    }

    std::string seedName = ct->name + ct->seedType;
    int seedPrice = static_cast<int>(ct->basePrice * 0.5);
    int totalSeeds = seedCount * qty;

    // 작물 제거 후 씨앗 추가
    player.getInventory().removeItem(selectedName, qty);
    player.getInventory().addItem(Item(seedName, totalSeeds, seedPrice));

    std::cout << "Converted " << qty << "x " << selectedName
              << " → " << totalSeeds << "x " << seedName << "!\n";
}
