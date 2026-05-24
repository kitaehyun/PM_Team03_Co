#pragma once

#include "core/GameState.h"
#include "core/SaveManager.h"
#include "world/World.h"

class FarmRegion;
class BarnRegion;
class StorageRegion;
class ResidenceRegion;

class Game {
public:
    Game();
    ~Game();
    void run();

private:
    void printMenu() const;
    void processCommand(char command);
    void movePlayer(int dx, int dy);
    void checkPortal(Direction direction);
    void checkBuildingPortal();  // 건축물 포탈 체크
    void checkExitPortal();      // Exit 포탈 체크
    void displayCurrentMap() const;
    void showFarmStatus() const;

    GameState gameState;
    SaveManager saveManager;
    bool running;
    
    // 건축물 Region들
    FarmRegion* farmRegion;
    BarnRegion* barnRegion;
    StorageRegion* storageRegion;
    ResidenceRegion* residenceRegion;
    
    // 현재 어느 Region에 있는지
    enum class CurrentLocation {
        MainWorld,
        FarmBuilding,
        BarnBuilding,
        StorageBuilding,
        ResidenceBuilding
    };
    CurrentLocation currentLocation;
};
