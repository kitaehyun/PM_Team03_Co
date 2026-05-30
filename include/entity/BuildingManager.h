#pragma once 
#include <iostream>
#include <cstddef>
#include <vector>
#include "entity/Entity.h" // 맵 배치 및 상호작용을 위해 Entity 인터페이스(부모)를 가져옵니다.
#include "item/Inventory.h"
#include "item/Item.h"
#include "player/Player.h"

// 상호작용(interact) 함수에서 플레이어 정보를 사용하기 위한 '전방 선언'입니다.
// Player.h 전체를 가져오지 않아도 "Player라는 클래스가 있다"고 컴파일러에게 미리 알려줍니다.
class Player;

// 건물들이 레벨업할 때 필요한 '비용(cost)'과 '보상 경험치(rewardExp)'를 묶어놓은 구조체입니다.
struct UpgradeInfo {
    int cost;
    int rewardExp;
};

// ==========================================
// 1. 거주지 클래스 (Residence)
// - 역할: 플레이어가 잠을 자거나, 경험치 획득량 증가 버프를 제공합니다.
// ==========================================
class Residence : public Entity {
private:
    int level = 1; // 게임 시작 시 기본 레벨은 항상 1입니다.
    
    // 업그레이드 데이터 표 (인덱스 = 목표 레벨)
    // [0]과 [1]은 사용하지 않음 (1레벨은 기본이므로 비용 0)
    // [2]: 2레벨로 갈 때 400 골드 필요, 10 경험치 보상
    // [3]: 3레벨로 갈 때 1200 골드 필요, 20 경험치 보상
    UpgradeInfo table[4] = { {0,0}, {0,0}, {400, 10}, {1200, 20} };

public:
    // 고유 ID 201번과 "Residence"라는 이름으로 부모(Entity)를 초기화합니다.
    Residence() : Entity(201, "Residence") {}

    // 시간(턴)이 지날 때 호출되는 함수 (거주지는 턴마다 특별히 할 일이 없어 비워둡니다)
    void update() override {}

    // 플레이어가 거주지 앞에서 상호작용 키를 눌렀을 때 실행됩니다.
    void interact(Player& player) override {
        std::cout << "\n[Residence] You arrived at your house. (Current Level: " << level << ")" << std::endl;
    }

    // 세이브 파일에 현재 건물의 레벨을 숫자로 기록합니다.
    void save(std::ostream& out) const override { 
        out << level << "\n"; 
    }

    // 세이브 파일에서 숫자를 읽어와 현재 레벨을 복구합니다.
    void load(std::istream& in) override { 
        in >> level; 
    }

    // 현재 레벨을 바깥에서 확인할 때 사용합니다.
    int getLevel() const { return level; }
    
    // 다음 레벨로 가기 위한 비용을 계산합니다. (3레벨 도달 시 업그레이드 불가 상태인 -1 반환)
    int getUpgradeCost() const { return (level < 3) ? table[level + 1].cost : -1; }
    
    // 업그레이드 성공 시 유저에게 지급할 경험치를 반환합니다.
    int getRewardExp() const { return (level < 3) ? table[level + 1].rewardExp : 0; }
    
    // 현재 레벨에 따른 경험치 보너스 배율 (1레벨: 1배, 2레벨: 1.1배, 3레벨: 1.2배)
    float getExpMultiplier() const { return (level == 2) ? 1.1f : (level == 3) ? 1.2f : 1.0f; }
    
    // 외부(예: 치트키, 이벤트 등)에서 레벨을 강제로 설정할 때 사용합니다.
    void setLevel(int lvl) { level = lvl; }
    
    // 업그레이드 실행 함수 (최대 3레벨까지만 1씩 증가시킵니다)
    void upgrade() { if (level < 3) level++; }
};

// ==========================================
// 2. 저장고 클래스 (Storage)
// - 역할: 플레이어의 인벤토리(가방) 최대 칸 수를 늘려줍니다.
// ==========================================
class Storage : public Entity {
private:
    int level = 1;
    UpgradeInfo table[4] = { {0,0}, {0,0}, {300, 5}, {800, 12} };
    
    // 레벨별 제공하는 인벤토리 최대 칸 수 (1레벨: 10칸, 2레벨: 20칸, 3레벨: 30칸)
    int slots[4] = { 0, 10, 20, 30 };
    Inventory warehouse;

public:
    // 고유 ID 202번, 이름 "Storage" 설정
    Storage() : Entity(202, "Storage") {
        warehouse.setMaxSlots(getMaxSlots());
    }

    void update() override {}

    void interact(Player& player) override {

        while (true) {

            std::cout << "\n====== STORAGE ======\n";
            std::cout << "Used Slots: "
                    << warehouse.getUsedSlots()
                    << "/"
                    << getMaxSlots()
                      << "\n";

            std::cout << "1. Deposit Item\n";
            std::cout << "2. Withdraw Item\n";
            std::cout << "3. View Stored Items\n";
            std::cout << "0. Exit\n";
            std::cout << "> ";

            int choice;
            if (!(std::cin >> choice)) {

                std::cin.clear();

                std::cin.ignore(10000, '\n');

                std::cout << "Invalid input.\n";

                continue;
            }

            if (choice == 0) {
                break;
            }

            if (choice == 1) {
                const auto& inventorySlots = player.getInventory().getSlots();
                if (inventorySlots.empty()) {
                    std::cout << "Inventory is empty.\n";
                    continue;
                }

                std::cout << "\n=== Your Inventory ===\n";
                for (std::size_t i = 0; i < inventorySlots.size(); ++i) {
                    const Item& item = inventorySlots[i];
                    std::cout << (i + 1) << ". " << item.getName()
                              << " [" << item.getId() << "]"
                              << " x" << item.getQuantity()
                              << "/" << item.getMaxStack() << "\n";
                }
                std::cout << "0. Cancel\n";
                std::cout << "Item number: ";

                int itemNumber;
                if (!(std::cin >> itemNumber)) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    std::cout << "Invalid item number.\n";
                    continue;
                }

                if (itemNumber == 0) {
                    continue;
                }

                if (itemNumber < 1 || itemNumber > static_cast<int>(inventorySlots.size())) {
                    std::cout << "Invalid item number.\n";
                    continue;
                }

                const Item& selected = inventorySlots[static_cast<std::size_t>(itemNumber - 1)];
                int quantity;

                std::cout << "Quantity (max " << selected.getQuantity() << "): ";

                if (!(std::cin >> quantity)) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    std::cout << "Invalid quantity.\n";
                    continue;
                }

                if (deposit(player, selected.getId(), quantity)) {
                    std::cout << "Deposit success.\n";
                }
                else {
                    std::cout << "Deposit failed.\n";
                }
            }

            else if (choice == 2) {
                const auto& storedSlots = warehouse.getSlots();
                if (storedSlots.empty()) {
                    std::cout << "Storage is empty.\n";
                    continue;
                }

                std::cout << "\n=== Stored Items ===\n";
                for (std::size_t i = 0; i < storedSlots.size(); ++i) {
                    const Item& item = storedSlots[i];
                    std::cout << (i + 1) << ". " << item.getName()
                              << " [" << item.getId() << "]"
                              << " x" << item.getQuantity()
                              << "/" << item.getMaxStack() << "\n";
                }
                std::cout << "0. Cancel\n";
                std::cout << "Item number: ";

                int itemNumber;
                if (!(std::cin >> itemNumber)) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    std::cout << "Invalid item number.\n";
                    continue;
                }

                if (itemNumber == 0) {
                    continue;
                }

                if (itemNumber < 1 || itemNumber > static_cast<int>(storedSlots.size())) {
                    std::cout << "Invalid item number.\n";
                    continue;
                }

                const Item& selected = storedSlots[static_cast<std::size_t>(itemNumber - 1)];
                int quantity;

                std::cout << "Quantity (max " << selected.getQuantity() << "): ";
                if (!(std::cin >> quantity)) {
                    std::cin.clear();
                    std::cin.ignore(10000, '\n');
                    std::cout << "Invalid quantity.\n";
                    continue;
                }

                if (withdraw(player, selected.getId(), quantity)) {
                    std::cout << "Withdraw success.\n";
                }
                else {
                    std::cout << "Withdraw failed.\n";
                }
            }   

            else if (choice == 3) {

                warehouse.print();
            }
        }
    }

    void save(std::ostream& out) const override {
        out << level << '\n';
        warehouse.save(out);
    }

    void load(std::istream& in) override {
        in >> level;
        warehouse.load(in);
        warehouse.setMaxSlots(getMaxSlots());
    }

    int getLevel() const { return level; }
    int getUpgradeCost() const { return (level < 3) ? table[level + 1].cost : -1; }
    int getRewardExp() const { return (level < 3) ? table[level + 1].rewardExp : 0; }
    
    // 저장고의 핵심 기능: 현재 레벨에 맞는 최대 슬롯 개수를 반환합니다.
    int getMaxSlots() const { return slots[level]; } 
    


    void setLevel(int lvl) {
        level = lvl;
        warehouse.setMaxSlots(getMaxSlots());
    }
    void upgrade() {
        if (level < 3) {
            level++;
            warehouse.setMaxSlots(getMaxSlots());
        }
    }

    bool deposit(Player& player,
             const std::string& itemId,
             int quantity)
    {
        if (quantity <= 0)
            return false;

        auto& inv = player.getInventory();

        if (!inv.hasItem(itemId, quantity))
            return false;

        Item* src = inv.findItem(itemId);

        if (src == nullptr)
            return false;

        Item moved = *src;

        moved.setQuantity(quantity);

        if (!warehouse.canAddItem(moved))
            return false;

        if (!inv.removeItem(itemId, quantity))
            return false;

        if (!warehouse.addItem(moved)) {
            inv.addItem(moved);
            return false;
        }

        return true;
    }

    bool withdraw(Player& player,
              const std::string& itemId,
              int quantity)
    {
        if (quantity <= 0)
            return false;

        if (!warehouse.hasItem(itemId, quantity))
            return false;

        Item* src = warehouse.findItem(itemId);

        if (src == nullptr)
            return false;

        Item moved = *src;

        moved.setQuantity(quantity);

        if (!player.getInventory().canAddItem(moved))
            return false;

        if (!warehouse.removeItem(itemId, quantity))
            return false;

        if (!player.getInventory().addItem(moved)) {
            warehouse.addItem(moved);
            return false;
        }

        return true;
    }

    bool canStoreNewItem(const std::string& itemId) const {
        if (warehouse.findItem(itemId) != nullptr) {
            return true;
        }
        return warehouse.getUsedSlots() < getMaxSlots();
    }

    void printStoredItems() const {
        warehouse.print();
    }

};

// ==========================================
// 3. 축사 클래스 (Barn)
// - 역할: 가축을 기르고 생산물(우유, 달걀 등)을 얻는 공간입니다.
// ==========================================
class Livestock;  // 전방 선언

class Barn : public Entity {
private:
    int level = 1;
    UpgradeInfo table[4] = { {0,0}, {0,0}, {500, 8}, {1500, 18} };
    std::vector<Livestock*> animals;  // 사육 중인 가축 목록

public:
    // 고유 ID 203번, 이름 "Barn" 설정
    Barn() : Entity(203, "Barn") {}
    
    ~Barn() {
        clearAnimals();
    }

    // 매 턴(하루)마다 가축들이 생산물을 만들어내는 자동화 로직
    void update() override;

    void interact(Player& player) override {
        std::cout << "\n[Barn] Opening animal care menu. (Current Level: " << level << ")" << std::endl;
    }

    void save(std::ostream& out) const override;
    void load(std::istream& in) override;

    int getLevel() const { return level; }
    int getUpgradeCost() const { return (level < 3) ? table[level + 1].cost : -1; }
    int getRewardExp() const { return (level < 3) ? table[level + 1].rewardExp : 0; }
    
    // 축사의 핵심 기능: 레벨에 따른 최대 사육 가능 동물 수 (1레벨: 4마리, 2레벨: 7마리, 3레벨: 10마리)
    int getMaxAnimals() const { 
        if (level == 1) return 4;
        if (level == 2) return 7;
        return 10;
    }
    
    // 현재 사육 중인 동물 수
    int getCurrentAnimalCount() const {
        int count = 0;
        for (const auto* animal : animals) {
            if (animal != nullptr) count++;
        }
        return count;
    }
    
    // 동물 추가 가능 여부
    bool canAddAnimal() const {
        return getCurrentAnimalCount() < getMaxAnimals();
    }
    
    // 동물 추가
    bool addAnimal(Livestock* animal) {
        if (canAddAnimal() && animal != nullptr) {
            animals.push_back(animal);
            return true;
        }
        return false;
    }
    
    // 가축 목록 가져오기
    std::vector<Livestock*>& getAnimals() { return animals; }
    const std::vector<Livestock*>& getAnimals() const { return animals; }
    
    void triggerPlague();
    void clearAnimals();
    int removeDeadAnimals();
    bool removeAnimalAt(std::size_t index);
    
    void setLevel(int lvl) { level = lvl; }
    void upgrade() { if (level < 3) level++; }
};

// ==========================================
// 4. 농장 클래스 (Farm)
// - 역할: 작물 경작 타일 수를 관리하고, 수확량을 뻥튀기해 줍니다.
// ==========================================
class Farm : public Entity {
private:
    int level = 1;
    UpgradeInfo table[4] = { {0,0}, {0,0}, {600, 15}, {2000, 20} };

public:
    // 고유 ID 204번, 이름 "Farm" 설정
    Farm() : Entity(204, "Farm") {}

    void update() override {}

    void interact(Player& player) override {
        std::cout << "\n[Greenhouse] Greenhouse Management. (Current Level: " << level << ")" << std::endl;
    }

    void save(std::ostream& out) const override { 
        out << level << "\n"; 
    }

    void load(std::istream& in) override { 
        in >> level; 
    }

    int getLevel() const { return level; }
    int getUpgradeCost() const { return (level < 3) ? table[level + 1].cost : -1; }
    int getRewardExp() const { return (level < 3) ? table[level + 1].rewardExp : 0; }
    
    // 농장의 핵심 기능: 기본 수확량(base)을 넣으면 3레벨일 때 2배로 계산해서 돌려줍니다.
    int getHarvestYield(int base) const { return (level == 3) ? base * 2 : base; }
    
    // 농장의 핵심 기능: 레벨에 따른 경작 가능 타일 수 (1레벨: 15칸, 2레벨: 30칸, 3레벨: 60칸)
    int getMaxTiles() const {
        if (level == 1) return 15;
        if (level == 2) return 30;
        return 60;
    }
    
    void setLevel(int lvl) { level = lvl; }
    void upgrade() { if (level < 3) level++; }
};

// ==========================================
// 5. 빌딩 매니저 (BuildingManager)
// - 역할: 위 4개의 건물을 그룹으로 묶어서 시스템적으로 통제하는 사령탑입니다.
// - 주의: 이 매니저 자체는 맵에 배치되는 실체가 아니므로 Entity를 상속받지 않습니다.
// ==========================================
class BuildingManager {
private:
    // 4개의 건축물 객체를 멤버 변수로 소유합니다.
    Residence residence;
    Storage storage;
    Barn barn;
    Farm farm;
    double residenceExpRemainder = 0.0;

public:
    // 컴파일러가 기본 생성자를 알아서 만들도록 지정 (초기화할 특별한 내용이 없음)
    BuildingManager() = default; 

    // 외부에서 특정 건물의 데이터를 수정할 수 있도록 원본(참조형 &)을 반환합니다.
    Residence& getResidence() { return residence; }
    Storage& getStorage() { return storage; }
    Barn& getBarn() { return barn; }
    Farm& getFarm() { return farm; }

    // (const 버전) 데이터를 수정하지 않고 "읽기만" 할 때 안전하게 원본을 반환합니다.
    const Residence& getResidence() const { return residence; }
    const Storage& getStorage() const { return storage; }
    const Barn& getBarn() const { return barn; }
    const Farm& getFarm() const { return farm; }

    int applyResidenceExpBonus(int baseExp) {
        if (baseExp <= 0) {
            return 0;
        }

        const double scaledExp = baseExp * residence.getExpMultiplier() + residenceExpRemainder;
        const int adjustedExp = static_cast<int>(scaledExp + 0.0001);
        residenceExpRemainder = scaledExp - adjustedExp;
        if (residenceExpRemainder < 0.0) {
            residenceExpRemainder = 0.0;
        }

        if (adjustedExp < 1) {
            residenceExpRemainder = 0.0;
            return 1;
        }

        return adjustedExp;
    }

    void save(std::ostream& out) const;
    void load(std::istream& in);
};
