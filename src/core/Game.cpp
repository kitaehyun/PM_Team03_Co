#include "core/Game.h"

#include "entity/Crop.h"

#include <cctype>
#include <filesystem>
#include <iostream>
#include <limits>

namespace {
constexpr const char* SaveFilePath = "saves/save.txt";
constexpr int PotatoGrowthTime = 3;
constexpr int PotatoBasePrice = 20;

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
    default:
        return tile;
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
    std::cout << "Commands\n";
    std::cout << "w/a/s/d - move | p - purify | t - till | g - plant potato\n";
    std::cout << "r - water crop | h - harvest crop | e or 3 - next day | v - sell potatoes\n";
    std::cout << "i - inventory | m or 9 - map/status | 7 - save | 8 - load | q or 0 - quit\n";
}

void Game::processCommand(char command) {
    Player& player = gameState.getPlayer();
    Region& region = gameState.getWorld().getCurrentRegion();

    // 건물을 관리하는 매니저를 gameState에서 불러옵니다.
    auto& bm = gameState.getBuildingManager();

    switch (command) {

    // --- [건축 시스템 임시 테스트용 코드 시작] ---
    case '1':
        bm.getResidence().upgrade();
        std::cout << "\n[Residence Upgraded!] Current Level: " << bm.getResidence().getLevel() << std::endl;
        std::cout << "   -> Exp Multiplier: " << bm.getResidence().getExpMultiplier() << "x\n" << std::endl;
        break;

    case '2':
        bm.getStorage().interact(player); // 실제
        break;

    case '4':
        bm.getBarn().upgrade();
        std::cout << "\n[Barn Upgraded!] Current Level: " << bm.getBarn().getLevel() << std::endl;
        std::cout << "   -> Next Upgrade Cost: " << bm.getBarn().getUpgradeCost() << " Gold\n" << std::endl;
        break;

    case '5':
        bm.getFarm().upgrade();
        std::cout << "\n[Farm Upgraded!] Current Level: " << bm.getFarm().getLevel() << std::endl;
        std::cout << "   -> (Test) Base 10 Harvest Yield: " << bm.getFarm().getHarvestYield(10) << "\n" << std::endl;
        break;
    // --- [건축 시스템 임시 테스트용 코드 끝] ---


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
        if (region.tillTile(player, player.getX(), player.getY())) {
            std::cout << "Tilled this clean tile into a farm plot.\n";
        } else {
            std::cout << "Cannot till this tile. It must be clean land with no crop.\n";
        }
        break;

    case 'g':
        if (region.plantCropAt(player.getX(), player.getY(),
                               new Crop("Potato", PotatoGrowthTime, PotatoBasePrice))) {
            std::cout << "Planted a potato here.\n";
        } else {
            std::cout << "Cannot plant here. Potatoes need an empty farm plot.\n";
        }
        break;

    case 'r':
        if (region.waterCropAt(player.getX(), player.getY())) {
            std::cout << "Watered the crop here.\n";
        } else {
            std::cout << "There is no crop here to water.\n";
        }
        break;

    case 'h':
        if (region.harvestCropAt(player.getX(), player.getY(), player)) {
            std::cout << "Harvested the crop here.\n";
        } else {
            std::cout << "There is no harvestable crop here.\n";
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

    Direction direction = Direction::North;
    if (getPortalDirection(player.getX(), player.getY(), direction)) {
        checkPortal(direction);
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
    const World& world = gameState.getWorld();
    const Region& region = world.getCurrentRegion();

    std::cout << "=== Apocalypse Farm Rebirth ===\n";
    std::cout << "Day: " << gameState.getTimeManager().getCurrentDay()
              << " | Region: " << world.getCurrentRegionIndex()
              << " (" << world.getCurrentRegionName() << ")"
              << " | Pos: (" << player.getX() << ", " << player.getY() << ")"
              << " | Level: " << player.getLevel()
              << " | Money: " << player.getMoney() << '\n';

    for (int y = 0; y < Region::Height; ++y) {
        for (int x = 0; x < Region::Width; ++x) {
            if (player.getX() == x && player.getY() == y) {
                std::cout << '@';
                continue;
            }

            const Crop* crop = region.getCropAt(x, y);
            if (crop != nullptr) {
                if (crop->isWatered() && !crop->isHarvestable()) {
                    std::cout << 'o';
                    continue;
                }

                std::cout << (crop->isHarvestable() ? '*' : '+');
                continue;
            }

            std::cout << displayTile(region.getTile(x, y));
        }
        std::cout << '\n';
    }

    std::cout << "Legend: @ player, . clean, = farm, x polluted, ~ water, # ruin, H home, S shop, M market, + crop, o watered crop, * ready\n";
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
