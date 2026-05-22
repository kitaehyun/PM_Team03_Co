#pragma once

#include "core/GameState.h"
#include "core/SaveManager.h"

class Game {
public:
    Game();
    void run();

private:
    void printMenu() const;
    void processCommand(char command);
    void movePlayer(int dx, int dy);
    void checkPortal();
    void displayCurrentMap() const;
    void showFarmStatus() const;

    GameState gameState;
    SaveManager saveManager;
    bool running;
};
