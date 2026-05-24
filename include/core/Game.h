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
};
