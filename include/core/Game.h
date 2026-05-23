#pragma once

#include "core/GameState.h"
#include "core/SaveManager.h"
#include "world/World.h"

class Game {
public:
    Game();
    void run();

private:
    void printMenu() const;
    void processCommand(char command);
    void interact();
    void openShop();
    void openMarketplace();
    void movePlayer(int dx, int dy);
    void checkPortal(Direction direction);
    void displayCurrentMap() const;
    void showFarmStatus() const;

    GameState gameState;
    SaveManager saveManager;
    bool running;
};
