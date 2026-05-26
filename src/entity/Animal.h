#pragma once

#include "entity/Entity.h"
#include <string>

// 동물 엔티티 클래스
class Animal : public Entity {
public:
    Animal();
    Animal(const std::string& animalType, int productionTime, const std::string& productName);
    
    void update() override;
    void interact(Player& player) override;
    
    bool canProduce() const;
    std::string getProduct() const;
    void resetProduction();
    
    int getDaysSinceProduction() const;
    std::string getAnimalType() const;
    
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;
    
private:
    std::string animalType;      // "Cow", "Chicken", etc.
    std::string productName;     // "Milk", "Egg", etc.
    int productionTime;          // 생산 주기 (일)
    int daysSinceProduction;     // 마지막 생산 이후 경과일
    static int nextId;
};
