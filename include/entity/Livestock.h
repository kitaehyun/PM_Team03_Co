#pragma once

#include "entity/Entity.h"
#include "item/Item.h"

#include <string>

// 가축 종류 데이터
struct LivestockType {
    std::string name;
    int unlockLevel;      // 해금 레벨
    int maxPollution;     // 최대 오염도
    int price;            // 구매 가격
    std::string product;  // 생산품 이름
    int productionTime;   // 생산 시간 (일)
    int collectExp;       // 생산품 수거 경험치
};

class Livestock : public Entity {
public:
    Livestock();
    Livestock(const LivestockType& type);

    void update() override;
    void interact(Player& player) override;

    bool isReadyToCollect() const;   // 생산품 수거 가능 여부
    bool isDead() const;             // 폐사 여부
    void kill();                     // 전염병으로 폐사
    Item collect();                  // 생산품 수거

    void checkPollution(int currentPollution);  // 오염도 체크

    const std::string& getProductName() const;
    int getProductionTime() const;
    int getDaysSinceLastCollection() const;
    int getMaxPollution() const;
    int getUnlockLevel() const;
    int getPrice() const;
    int getCollectExp() const;

    void save(std::ostream& out) const override;
    void load(std::istream& in) override;
   


private:
    static int nextId;

    LivestockType livestockType;
    int daysSinceLastCollection;  // 마지막 수거 후 경과 일수
    bool dead;                    // 폐사 여부
};
