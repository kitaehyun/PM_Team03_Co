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
    void interact();
    void openShop();
    void openMarketplace();
    void movePlayer(int dx, int dy);
    void checkPortal(Direction direction);
    void checkBuildingPortal();  // 건축물 포탈 체크
    void checkExitPortal();      // Exit 포탈 체크
    void displayCurrentMap() const;
    void showFarmStatus() const;

    // 새로 추가된 함수
    void plantCrop(int cropIndex);   // 작물 심기
    void sellItem();                 // 아이템 판매
    void buyFromShop();
    void buyCropSeed();
    void buyLivestock();
    void convertToSeed();  // 작물 → 씨앗/모종 변환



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
