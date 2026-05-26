#include "core/Game.h"

#include "entity/Crop.h"
#include "entity/CropData.h"
#include "entity/Livestock.h"
#include "entity/LivestockData.h"
#include "item/ItemDatabase.h"
#include "world/BarnRegion.h"
#include "world/FarmRegion.h"
#include "world/ResidenceRegion.h"
#include "world/StorageRegion.h"

#include <cctype>
#include <filesystem>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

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
    case 'C': return '.';
    case 'F': return '=';
    case 'P': return 'x';
    case 'W': return '~';
    case 'R': return '#';
    case 'H': return 'H';
    case 'S': return 'S';
    case 'M': return 'M';
    case 'B': return 'B';
    case 'L': return 'L';
    case 'E': return 'E';
    default: return tile;
    }
}
}

Game::Game() : running(true), currentLocation(CurrentLocation::MainWorld) {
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
        std::cout << "\n";
    }
}

void Game::printMenu() const {
    std::cout << "=== Commands ===\n";
    std::cout << "[Move]      w/a/s/d - move\n";
    std::cout << "[Farm]      p - purify | t - till | r - water | h - harvest | 1-9 - plant\n";
    std::cout << "[Livestock] b - build pen | c - collect product\n";
    std::cout << "[Market]    e - interact tile | x - crop/livestock shop | k - convert seed | v - sell item | u - upgrades\n";
    std::cout << "[Other]     i - inventory | m - status | z - pollution | o - storage | n - next day | f - save | l - load | q/0 - quit\n";
}

void Game::processCommand(char command) {
    Player& player = gameState.getPlayer();
    Region& mainRegion = gameState.getWorld().getCurrentRegion();
    Region* region = &mainRegion;

    switch (currentLocation) {
    case CurrentLocation::FarmBuilding:
        region = farmRegion;
        break;
    case CurrentLocation::BarnBuilding:
        region = barnRegion;
        break;
    case CurrentLocation::StorageBuilding:
        region = storageRegion;
        break;
    case CurrentLocation::ResidenceBuilding:
        region = residenceRegion;
        break;
    case CurrentLocation::MainWorld:
        break;
    }

    switch (command) {
    case 'w': movePlayer(0, -1); break;
    case 'a': movePlayer(-1, 0); break;
    case 's': movePlayer(0, 1); break;
    case 'd': movePlayer(1, 0); break;

    case 'p':
        if (region->purifyTile(player, player.getX(), player.getY())) {
            const int purified = gameState.getPollutionSystem().purifyAt(player.getX(), player.getY(), 10);
            std::cout << "Purified this tile for 25 money. Pollution: "
                      << region->getPollutionLevel()
                      << " | System purified: " << purified << "\n";
        } else {
            std::cout << "Cannot purify. Must be polluted tile (x) and have 25 money.\n";
        }
        break;

    case 't':
        if (region->tillTile(player, player.getX(), player.getY())) {
            std::cout << "Tilled this clean tile into a farm plot.\n";
        } else {
            std::cout << "Cannot till. Must be clean land with no crop.\n";
        }
        break;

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
        if (region->waterCropAt(player.getX(), player.getY())) {
            std::cout << "Watered the crop here.\n";
        } else {
            std::cout << "No crop here to water.\n";
        }
        break;

    case 'h':
        if (region->harvestCropAt(player.getX(), player.getY(), player)) {
            std::cout << "Harvested the crop.\n";
        } else {
            std::cout << "No harvestable crop here.\n";
        }
        break;

    case 'b':
        if (region->buildLivestockPen(player, player.getX(), player.getY())) {
            std::cout << "Built a livestock pen here for 100 money.\n";
        } else {
            std::cout << "Cannot build pen. Must be clean tile (.) and have 100 money.\n";
        }
        break;

    case 'c':
        if (region->collectLivestockAt(player.getX(), player.getY(), player)) {
            std::cout << "Collected product from livestock.\n";
        } else {
            const Livestock* livestock = region->getLivestockAt(player.getX(), player.getY());
            if (livestock == nullptr) {
                std::cout << "No livestock here.\n";
            } else if (livestock->isDead()) {
                std::cout << "This livestock is dead.\n";
            } else {
                std::cout << "Not ready yet ("
                          << livestock->getDaysSinceLastCollection()
                          << "/" << livestock->getProductionTime() << " days).\n";
            }
        }
        break;

    case 'e':
        interact();
        break;

    case 'x':
        buyFromShop();
        break;

    case 'k':
        convertToSeed();
        break;

    case 'u':
        gameState.getMarketplace().showBuildingUpgradeShop(player, gameState.getBuildingManager());
        break;

    case 'o':
        gameState.getBuildingManager().getStorage().interact(player);
        break;

    case 'n':
        gameState.getTimeManager().nextDay();
        gameState.update();
        farmRegion->update();
        barnRegion->update();
        gameState.getMarketplace().updateDailyPrices();
        std::cout << "A new day begins. Day "
                  << gameState.getTimeManager().getCurrentDay() << "\n";
        std::cout << "Current pollution: " << region->getPollutionLevel() << "\n";
        if (!gameState.getLastEvent().empty()) {
            std::cout << gameState.getLastEvent() << "\n";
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

    case 'z': {
        const PollutionSystem& pollution = gameState.getPollutionSystem();
        std::cout << "=== Pollution System ===\n";
        std::cout << "General: " << static_cast<int>(pollution.getGeneralPollutionValue())
                  << " (" << pollution.getGeneralStageName() << ")\n";
        std::cout << "Air: " << pollution.getAirPollution().getPollution().getValue()
                  << " (" << pollution.getAirPollution().getPollution().stageName() << ")\n";
        std::cout << "Water: " << pollution.getWaterPollution().getPollution().getValue()
                  << " (" << pollution.getWaterPollution().getPollution().stageName() << ")\n";
        std::cout << "Soil zones:\n";
        for (const SoilPollution& zone : pollution.getSoilPollutionManager().getSoilPollutionSet()) {
            const PollutionRect& rect = zone.getZone();
            std::cout << "- Zone " << zone.getZoneId()
                      << " pos(" << rect.x << "," << rect.y << ")"
                      << " size(" << rect.width << "x" << rect.height << ")"
                      << " value " << zone.getPollution().getValue()
                      << " (" << zone.getPollution().stageName() << ")\n";
        }
        break;
    }

    case 'f':
        std::filesystem::create_directories("saves");
        if (saveManager.saveGame(gameState, SaveFilePath)) {
            std::cout << "Game saved to " << SaveFilePath << ".\n";
        } else {
            std::cout << "Failed to save game.\n";
        }
        break;

    case 'l':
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

void Game::interact() {
    const Player& player = gameState.getPlayer();
    const Region& region = gameState.getWorld().getCurrentRegion();
    const char tile = region.getTile(player.getX(), player.getY());

    if (tile == 'S') {
        openShop();
        return;
    }

    if (tile == 'M') {
        openMarketplace();
        return;
    }

    std::cout << "There is nothing to interact with here.\n";
}

void Game::openShop() {
    Player& player = gameState.getPlayer();
    const ItemDatabase itemDatabase;
    const auto& shopItems = gameState.getShop().getItems();

    if (shopItems.empty()) {
        std::cout << "The shop has nothing for sale.\n";
        return;
    }

    gameState.getShop().printItems(player, itemDatabase);

    int itemNumber = 0;
    std::cout << "Item number (0 to cancel): ";
    if (!(std::cin >> itemNumber)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid item number.\n";
        return;
    }

    if (itemNumber == 0) {
        std::cout << "Cancelled purchase.\n";
        return;
    }

    if (itemNumber < 1 || itemNumber > static_cast<int>(shopItems.size())) {
        std::cout << "Invalid item number.\n";
        return;
    }

    int quantity = 0;
    std::cout << "Quantity: ";
    if (!(std::cin >> quantity)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid quantity.\n";
        return;
    }

    const ShopItem& selectedItem = shopItems[static_cast<std::size_t>(itemNumber - 1)];
    const ItemData* itemData = itemDatabase.findItem(selectedItem.itemId);
    const std::string displayName = itemData == nullptr ? selectedItem.itemId : itemData->name;

    if (gameState.getShop().buy(player, selectedItem.itemId, quantity, itemDatabase)) {
        std::cout << "Bought " << quantity << " " << displayName << ".\n";
    } else {
        std::cout << "Could not buy " << displayName
                  << ". Check level, money, quantity, and inventory space.\n";
    }
}

void Game::openMarketplace() {
    Player& player = gameState.getPlayer();
    Marketplace& marketplace = gameState.getMarketplace();
    const ItemDatabase itemDatabase;

    std::vector<std::string> sellableItemIds;
    for (const Item& item : player.getInventory().getSlots()) {
        const std::string& itemId = item.getId();
        if (!marketplace.canSell(itemId)) {
            continue;
        }

        bool alreadyListed = false;
        for (const std::string& listedId : sellableItemIds) {
            if (listedId == itemId) {
                alreadyListed = true;
                break;
            }
        }

        if (!alreadyListed) {
            sellableItemIds.push_back(itemId);
        }
    }

    if (sellableItemIds.empty()) {
        marketplace.printSellableItems(player, itemDatabase);
        return;
    }

    std::cout << "Marketplace sell list\n";
    for (std::size_t i = 0; i < sellableItemIds.size(); ++i) {
        const std::string& itemId = sellableItemIds[i];
        const ItemData* itemData = itemDatabase.findItem(itemId);
        const std::string displayName = itemData == nullptr ? itemId : itemData->name;
        std::cout << (i + 1) << ". " << displayName
                  << " [" << itemId << "]"
                  << " owned: " << player.getInventory().getTotalQuantity(itemId)
                  << " price: " << marketplace.getSellPrice(itemId) << "\n";
    }

    int itemNumber = 0;
    std::cout << "Item number (0 to cancel): ";
    if (!(std::cin >> itemNumber)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid item number.\n";
        return;
    }

    if (itemNumber == 0) {
        std::cout << "Cancelled sale.\n";
        return;
    }

    if (itemNumber < 1 || itemNumber > static_cast<int>(sellableItemIds.size())) {
        std::cout << "Invalid item number.\n";
        return;
    }

    int quantity = 0;
    std::cout << "Quantity: ";
    if (!(std::cin >> quantity)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid quantity.\n";
        return;
    }

    const std::string& selectedItemId = sellableItemIds[static_cast<std::size_t>(itemNumber - 1)];
    const int price = marketplace.getSellPrice(selectedItemId);
    const ItemData* itemData = itemDatabase.findItem(selectedItemId);
    const std::string displayName = itemData == nullptr ? selectedItemId : itemData->name;

    if (marketplace.sell(player, selectedItemId, quantity)) {
        std::cout << "Sold " << quantity << " " << displayName
                  << " for " << (price * quantity) << ".\n";
    } else {
        std::cout << "Could not sell " << displayName
                  << ". Check quantity and market rules.\n";
    }
}

void Game::plantCrop(int cropIndex) {
    Player& player = gameState.getPlayer();
    Region* region = currentLocation == CurrentLocation::FarmBuilding
                         ? static_cast<Region*>(farmRegion)
                         : &gameState.getWorld().getCurrentRegion();
    const auto& cropTypes = getAllCropTypes();

    if (cropIndex < 0 || cropIndex >= static_cast<int>(cropTypes.size())) {
        std::cout << "Invalid crop index.\n";
        return;
    }

    const CropType& cropType = cropTypes[static_cast<std::size_t>(cropIndex)];
    if (player.getLevel() < cropType.unlockLevel) {
        std::cout << cropType.name << " is locked. Required level: "
                  << cropType.unlockLevel << "\n";
        return;
    }

    if (region->getPollutionLevel() > cropType.maxPollution) {
        std::cout << cropType.name << " cannot grow here. Pollution too high ("
                  << region->getPollutionLevel() << " > " << cropType.maxPollution << ").\n";
        return;
    }

    const std::string seedName = cropType.name + cropType.seedType;
    if (!player.getInventory().hasItem(seedName, 1)) {
        std::cout << seedName << " not found in inventory. Buy it from the shop first.\n";
        return;
    }

    player.getInventory().removeItem(seedName, 1);
    if (region->plantCropAt(player.getX(), player.getY(), new Crop(cropType))) {
        std::cout << "Planted " << cropType.name << " here. (" << seedName << " used)\n";
    } else {
        player.getInventory().addItem(Item(seedName, 1, static_cast<int>(cropType.basePrice * 0.5)));
        std::cout << "Cannot plant here. Need empty farm plot (=).\n";
    }
}

void Game::sellItem() {
    Player& player = gameState.getPlayer();
    const auto& slots = player.getInventory().getSlots();

    if (slots.empty()) {
        std::cout << "Inventory is empty.\n";
        return;
    }

    std::cout << "=== Sell Items ===\n";
    for (std::size_t i = 0; i < slots.size(); ++i) {
        const Item& item = slots[i];
        std::cout << (i + 1) << ". " << item.getName()
                  << " [" << item.getId() << "]"
                  << " x" << item.getQuantity()
                  << " (price: " << item.getBasePrice() << " each)\n";
    }
    std::cout << "0. Cancel\nChoose item number: ";

    int choice = 0;
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }

    if (choice == 0) {
        std::cout << "Cancelled.\n";
        return;
    }
    if (choice < 1 || choice > static_cast<int>(slots.size())) {
        std::cout << "Invalid choice.\n";
        return;
    }

    const Item& selected = slots[static_cast<std::size_t>(choice - 1)];
    std::cout << "How many? (max " << selected.getQuantity() << "): ";
    int quantity = 0;
    if (!(std::cin >> quantity) || quantity <= 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }

    const int unitPrice = selected.getBasePrice();
    if (gameState.getMarketplace().sell(player, selected.getId(), quantity)) {
        std::cout << "Sold " << quantity << "x " << selected.getName()
                  << " for " << unitPrice * quantity << " money.\n";
    } else {
        std::cout << "Could not sell. Check quantity.\n";
    }
}

void Game::buyFromShop() {
    std::cout << "=== Farm Shop ===\n";
    std::cout << "1. Buy Crop Seed/Seedling\n";
    std::cout << "2. Buy Livestock\n";
    std::cout << "0. Exit\nChoose: ";

    int choice = 0;
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }

    if (choice == 1) {
        buyCropSeed();
    } else if (choice == 2) {
        buyLivestock();
    } else {
        std::cout << "Exited shop.\n";
    }
}

void Game::buyCropSeed() {
    Player& player = gameState.getPlayer();
    Region& region = gameState.getWorld().getCurrentRegion();
    const auto& cropTypes = getAllCropTypes();

    std::cout << "=== Crop Seeds/Seedlings ===\n";
    for (int i = 0; i < static_cast<int>(cropTypes.size()); ++i) {
        const CropType& cropType = cropTypes[static_cast<std::size_t>(i)];
        const bool locked = player.getLevel() < cropType.unlockLevel;
        const bool polluted = region.getPollutionLevel() > cropType.maxPollution;
        const int seedPrice = static_cast<int>(cropType.basePrice * 0.5);

        std::cout << (i + 1) << ". " << cropType.name
                  << " | Price: " << seedPrice
                  << " | Growth: " << cropType.growthTime << " days"
                  << " | Max pollution: " << cropType.maxPollution;
        if (locked) {
            std::cout << " [LOCKED: Lv." << cropType.unlockLevel << " required]";
        } else if (polluted) {
            std::cout << " [CANNOT GROW: pollution too high]";
        }
        std::cout << "\n";
    }
    std::cout << "0. Back\nChoose: ";

    int choice = 0;
    if (!(std::cin >> choice) || choice == 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }

    if (choice < 1 || choice > static_cast<int>(cropTypes.size())) {
        std::cout << "Invalid choice.\n";
        return;
    }

    const CropType& cropType = cropTypes[static_cast<std::size_t>(choice - 1)];
    if (player.getLevel() < cropType.unlockLevel) {
        std::cout << cropType.name << " is locked. Required level: "
                  << cropType.unlockLevel << "\n";
        return;
    }
    if (region.getPollutionLevel() > cropType.maxPollution) {
        std::cout << cropType.name << " cannot grow here. Pollution too high.\n";
        return;
    }

    std::cout << "How many? ";
    int quantity = 0;
    if (!(std::cin >> quantity) || quantity <= 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }

    const int seedPrice = static_cast<int>(cropType.basePrice * 0.5);
    const int totalPrice = seedPrice * quantity;
    if (!player.spendMoney(totalPrice)) {
        std::cout << "Not enough money. Need " << totalPrice << " money.\n";
        return;
    }

    const std::string seedName = cropType.name + cropType.seedType;
    if (!player.getInventory().addItem(Item(seedName, quantity, seedPrice))) {
        player.earnMoney(totalPrice);
        std::cout << "Not enough inventory space.\n";
        return;
    }

    std::cout << "Bought " << quantity << "x " << seedName
              << " for " << totalPrice << " money.\n";
}

void Game::buyLivestock() {
    Player& player = gameState.getPlayer();
    Region* region = currentLocation == CurrentLocation::BarnBuilding
                         ? static_cast<Region*>(barnRegion)
                         : &gameState.getWorld().getCurrentRegion();
    const auto& livestockTypes = getAllLivestockTypes();

    if (region->getTile(player.getX(), player.getY()) != 'L') {
        std::cout << "You must stand on a livestock pen (L) to buy livestock.\n";
        return;
    }
    if (region->hasLivestockAt(player.getX(), player.getY())) {
        std::cout << "This pen already has livestock.\n";
        return;
    }

    std::cout << "=== Available Livestock ===\n";
    for (int i = 0; i < static_cast<int>(livestockTypes.size()); ++i) {
        const LivestockType& type = livestockTypes[static_cast<std::size_t>(i)];
        const bool locked = player.getLevel() < type.unlockLevel;
        const bool polluted = region->getPollutionLevel() > type.maxPollution;

        std::cout << (i + 1) << ". " << type.name
                  << " | Price: " << type.price
                  << " | Product: " << type.product
                  << " (every " << type.productionTime << " days)"
                  << " | Max pollution: " << type.maxPollution;
        if (locked) {
            std::cout << " [LOCKED: Lv." << type.unlockLevel << " required]";
        } else if (polluted) {
            std::cout << " [CANNOT SURVIVE: pollution too high]";
        }
        std::cout << "\n";
    }
    std::cout << "0. Cancel\nChoose: ";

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

    const LivestockType& type = livestockTypes[static_cast<std::size_t>(choice - 1)];
    if (player.getLevel() < type.unlockLevel) {
        std::cout << type.name << " is locked. Required level: " << type.unlockLevel << "\n";
        return;
    }
    if (region->getPollutionLevel() > type.maxPollution) {
        std::cout << type.name << " cannot survive here. Pollution too high.\n";
        return;
    }
    if (!player.spendMoney(type.price)) {
        std::cout << "Not enough money. Need " << type.price << " money.\n";
        return;
    }

    region->placeLivestockAt(player.getX(), player.getY(), new Livestock(type));
    std::cout << "Bought " << type.name << " for " << type.price << " money.\n";
}

void Game::convertToSeed() {
    Player& player = gameState.getPlayer();
    std::vector<Item> cropItems;

    for (const Item& item : player.getInventory().getSlots()) {
        const std::string& itemName = item.getName();
        if (itemName.size() > 3 && itemName[0] == '[' && itemName[2] == ']') {
            cropItems.push_back(item);
        }
    }

    if (cropItems.empty()) {
        std::cout << "No harvested crops in inventory to convert.\n";
        return;
    }

    std::cout << "=== Convert Crop to Seed/Seedling ===\n";
    for (int i = 0; i < static_cast<int>(cropItems.size()); ++i) {
        const Item& item = cropItems[static_cast<std::size_t>(i)];
        const char grade = item.getName()[1];
        int seedCount = 1;
        switch (grade) {
        case 'S': seedCount = 4; break;
        case 'A': seedCount = 3; break;
        case 'B': seedCount = 2; break;
        case 'C': seedCount = 1; break;
        default: break;
        }

        const std::string cropName = item.getName().substr(3);
        const CropType* cropType = findCropType(cropName);
        const std::string seedName =
            cropType != nullptr ? cropType->name + cropType->seedType : cropName + " seed";
        std::cout << (i + 1) << ". " << item.getName()
                  << " x" << item.getQuantity()
                  << " -> " << seedName << " x" << seedCount << " per crop\n";
    }
    std::cout << "0. Cancel\nChoose: ";

    int choice = 0;
    if (!(std::cin >> choice) || choice == 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }

    if (choice < 1 || choice > static_cast<int>(cropItems.size())) {
        std::cout << "Invalid choice.\n";
        return;
    }

    const Item& selected = cropItems[static_cast<std::size_t>(choice - 1)];
    std::cout << "How many? (max " << selected.getQuantity() << "): ";
    int quantity = 0;
    if (!(std::cin >> quantity) || quantity <= 0 || quantity > selected.getQuantity()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Cancelled.\n";
        return;
    }

    const char grade = selected.getName()[1];
    int seedCount = 1;
    switch (grade) {
    case 'S': seedCount = 4; break;
    case 'A': seedCount = 3; break;
    case 'B': seedCount = 2; break;
    case 'C': seedCount = 1; break;
    default: break;
    }

    const std::string cropName = selected.getName().substr(3);
    const CropType* cropType = findCropType(cropName);
    if (cropType == nullptr) {
        std::cout << "Cannot find crop data.\n";
        return;
    }

    const std::string seedName = cropType->name + cropType->seedType;
    const int seedPrice = static_cast<int>(cropType->basePrice * 0.5);
    const int totalSeeds = seedCount * quantity;

    player.getInventory().removeItem(selected.getId(), quantity);
    if (!player.getInventory().addItem(Item(seedName, totalSeeds, seedPrice))) {
        player.getInventory().addItem(selected);
        std::cout << "Not enough inventory space.\n";
        return;
    }

    std::cout << "Converted " << quantity << "x " << selected.getName()
              << " -> " << totalSeeds << "x " << seedName << ".\n";
}

void Game::movePlayer(int dx, int dy) {
    Player& player = gameState.getPlayer();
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

    if (currentRegion == nullptr) return;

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

    if (currentLocation == CurrentLocation::MainWorld) {
        Direction direction = Direction::North;
        if (getPortalDirection(player.getX(), player.getY(), direction)) {
            checkPortal(direction);
        }
        checkBuildingPortal();
    } else {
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

void Game::checkBuildingPortal() {
    Player& player = gameState.getPlayer();
    Region& region = gameState.getWorld().getCurrentRegion();
    const char tile = region.getTile(player.getX(), player.getY());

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
        return;
    }

    std::cout << "Enter " << buildingName << "? (y/n): ";
    char confirm = '\0';
    if (!(std::cin >> confirm)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    confirm = static_cast<char>(std::tolower(static_cast<unsigned char>(confirm)));
    if (confirm == 'y' && targetRegion != nullptr) {
        currentLocation = targetLocation;
        player.setPosition(8, 6);
        std::cout << "Entered " << buildingName << ".\n";
        if (targetLocation == CurrentLocation::StorageBuilding) {
            gameState.getBuildingManager().getStorage().interact(player);
        }
    }
}

void Game::checkExitPortal() {
    Player& player = gameState.getPlayer();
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
    case CurrentLocation::MainWorld:
        return;
    }

    if (currentRegion == nullptr || currentRegion->getTile(player.getX(), player.getY()) != 'E') {
        return;
    }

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
        player.setPosition(8, 6);
        std::cout << "Returned to main area.\n";
    }
}

void Game::displayCurrentMap() const {
    const Player& player = gameState.getPlayer();
    const World& world = gameState.getWorld();
    const Region* currentRegion = nullptr;
    std::string locationName;

    switch (currentLocation) {
    case CurrentLocation::MainWorld:
        currentRegion = &world.getCurrentRegion();
        locationName = world.getCurrentRegionName();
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

    if (currentRegion == nullptr) return;

    std::cout << "=== Apocalypse Farm Rebirth ===\n";
    std::cout << "Day: " << gameState.getTimeManager().getCurrentDay()
              << " | Location: " << locationName
              << " | Pos: (" << player.getX() << ", " << player.getY() << ")"
              << " | Lv: " << player.getLevel()
              << " | EXP: " << player.getExp() << "/" << player.requiredExpForNextLevel();
    if (player.isMaxLevel()) {
        std::cout << " (MAX)";
    }
    std::cout << " | Slots: " << player.getInventory().getUsedSlots()
              << "/" << player.getInventory().getMaxSlots()
              << " | Money: " << player.getMoney()
              << " | Region Pollution: " << currentRegion->getPollutionLevel()
              << " | Global Pollution: "
              << static_cast<int>(gameState.getPollutionSystem().getGeneralPollutionValue())
              << "\n";

    if (currentLocation == CurrentLocation::FarmBuilding) {
        const FarmRegion* farm = static_cast<const FarmRegion*>(currentRegion);
        std::cout << "Crops: " << farm->getCurrentCropCount()
                  << "/" << farm->getMaxCropCount() << "\n";
    }
    if (currentLocation == CurrentLocation::BarnBuilding) {
        const Barn& barn = gameState.getBuildingManager().getBarn();
        std::cout << "Barn animals: " << barn.getCurrentAnimalCount()
                  << "/" << barn.getMaxAnimals() << "\n";
    }

    for (int y = 0; y < Region::Height; ++y) {
        for (int x = 0; x < Region::Width; ++x) {
            if (player.getX() == x && player.getY() == y) {
                std::cout << '@';
                continue;
            }

            const Livestock* livestock = currentRegion->getLivestockAt(x, y);
            if (livestock != nullptr) {
                std::cout << (livestock->isDead() ? 'X' : (livestock->isReadyToCollect() ? 'A' : 'l'));
                continue;
            }

            const Crop* crop = currentRegion->getCropAt(x, y);
            if (crop != nullptr) {
                if (crop->isContaminated()) {
                    std::cout << '!';
                } else if (crop->isWatered() && !crop->isHarvestable()) {
                    std::cout << 'o';
                } else {
                    std::cout << (crop->isHarvestable() ? '*' : '+');
                }
                continue;
            }

            std::cout << displayTile(currentRegion->getTile(x, y));
        }
        std::cout << "\n";
    }

    std::cout << "Legend: @ player | . clean | = farm | x polluted | ~ water | # ruin\n";
    std::cout << "        H home | S storage/shop | M farm/market | B barn | E exit | L pen\n";
    std::cout << "        l livestock | A ready | X dead | + crop | o watered | * harvest | ! contaminated\n";
}

void Game::showFarmStatus() const {
    const Player& player = gameState.getPlayer();
    const World& world = gameState.getWorld();
    const Region* region = currentLocation == CurrentLocation::FarmBuilding
                               ? static_cast<const Region*>(farmRegion)
                               : (currentLocation == CurrentLocation::BarnBuilding
                                      ? static_cast<const Region*>(barnRegion)
                                      : &world.getCurrentRegion());

    displayCurrentMap();
    std::cout << "\n=== Farm Status ===\n";
    std::cout << "Day: " << gameState.getTimeManager().getCurrentDay() << "\n";
    std::cout << "World region: " << (world.getCurrentRegionIndex() + 1)
              << " (" << world.getCurrentRegionName() << ")\n";
    std::cout << "Position: (" << player.getX() << ", " << player.getY() << ")\n";
    std::cout << "Level: " << player.getLevel() << "\n";
    std::cout << "Exp: " << player.getExp() << "/" << player.requiredExpForNextLevel() << "\n";
    std::cout << "Inventory slots: " << player.getInventory().getUsedSlots()
              << "/" << player.getInventory().getMaxSlots() << "\n";
    std::cout << "Money: " << player.getMoney() << "\n";
    std::cout << "Pollution: " << region->getPollutionLevel() << "\n";
    std::cout << "Global pollution: "
              << static_cast<int>(gameState.getPollutionSystem().getGeneralPollutionValue())
              << " (" << gameState.getPollutionSystem().getGeneralStageName() << ")\n";

    std::cout << "\n--- Crops (" << region->getCrops().size() << ") ---\n";
    if (region->getCrops().empty()) {
        std::cout << "No crops planted.\n";
    } else {
        for (const auto& pair : region->getCrops()) {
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

    std::cout << "\n--- Livestock (" << region->getLivestocks().size() << ") ---\n";
    if (region->getLivestocks().empty()) {
        std::cout << "No livestock.\n";
    } else {
        for (const auto& pair : region->getLivestocks()) {
            const Livestock* livestock = pair.second;
            if (livestock == nullptr) continue;
            std::cout << "- [" << pair.first << "] " << livestock->getName()
                      << " | Product: " << livestock->getProductName()
                      << " | Progress: " << livestock->getDaysSinceLastCollection()
                      << "/" << livestock->getProductionTime()
                      << (livestock->isDead() ? " [DEAD]" : "")
                      << (livestock->isReadyToCollect() ? " [READY]" : "")
                      << "\n";
        }
    }

    std::cout << "\n--- Inventory ---\n";
    player.getInventory().print();
    gameState.getMarketplace().printPrices();
}
