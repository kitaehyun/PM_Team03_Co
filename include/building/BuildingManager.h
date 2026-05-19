#pragma once 
#include <iostream>

// 건물들이 레벨업할 때 '얼마가 필요한지(cost)'와 '얼마의 경험치를 주는지(rewardExp)'를 묶어놓은 틀
struct UpgradeInfo {
    int cost;
    int rewardExp;
};

// ==========================================
// 1. 거주지 클래스 (경험치 버프 담당)
// ==========================================
class Residence {
private:
    int level = 1; // 게임이 처음 시작할 때 기본 레벨은 1
    
    // <레벨별 데이터 표> (인덱스 0, 1, 2, 3)
    // 인덱스 2(2레벨로 갈 때): 400원 필요, 10 EXP 보상
    // 인덱스 3(3레벨로 갈 때): 1200원 필요, 20 EXP 보상
    //가격, exp는 위에서와 마찬가지로 임의로 지정된 값이므로 수정 가능

    UpgradeInfo table[4] = { {0,0}, {0,0}, {400, 10}, {1200, 20} };

public:
    int getLevel() const { return level; } // 현재 레벨을 바깥에서 물어볼 때 대답해주는 함수

    // 다음 레벨로 가기 위한 비용을 알려줍니다. (3레벨이면 더 이상 업글 불가라 -1 반환)
    int getUpgradeCost() const { return (level < 3) ? table[level + 1].cost : -1; }
    
    // 업그레이드 성공 시 유저에게 줄 보상 경험치를 알려줍니다.
    int getRewardExp() const { return (level < 3) ? table[level + 1].rewardExp : 0; }
    
    // 레벨에 따른 경험치 획득 배율 (거주지 기능)
    // 2레벨이면 1.1배(10% 증가), 3레벨이면 1.2배(20% 증가), 1레벨이면 1.0배(기본)를 반환합니다.
    float getExpMultiplier() const { return (level == 2) ? 1.1f : (level == 3) ? 1.2f : 1.0f; }
    
    void setLevel(int lvl) { level = lvl; } // 세이브 파일에서 레벨을 불러올 때 강제로 레벨을 덮어씌우는 함수
    void upgrade() { if (level < 3) level++; } // 레벨을 1 올려줍니다. (3레벨 미만일 때만 작동)
};

// ==========================================
// 2. 저장고 클래스 (인벤토리 확장 담당)
// ==========================================
class Storage {
private:
    int level = 1;
    //가격, exp는 위에서와 마찬가지로 임의로 지정된 값이므로 수정 가능
    UpgradeInfo table[4] = { {0,0}, {0,0}, {300, 5}, {800, 12} };
    
    // [기획 연동] 레벨별 인벤토리 최대 칸 수! (1레벨: 10칸, 2레벨: 20칸, 3레벨: 30칸)
    int slots[4] = { 0, 10, 20, 30 }; 
public:
    int getLevel() const { return level; }
    int getUpgradeCost() const { return (level < 3) ? table[level + 1].cost : -1; }
    int getRewardExp() const { return (level < 3) ? table[level + 1].rewardExp : 0; }
    
    // 현재 레벨에 맞는 인벤토리 칸수를 알려줍니다.
    int getMaxSlots() const { return slots[level]; } 
    void setLevel(int lvl) { level = lvl; }
    void upgrade() { if (level < 3) level++; }
};

// ==========================================
// 3. 축사 클래스 (가축 담당)
// ==========================================
class Barn {
private:
    int level = 1;
    //가격, exp는 위에서와 마찬가지로 임의로 지정된 값이므로 수정 가능
    UpgradeInfo table[4] = { {0,0}, {0,0}, {500, 8}, {1500, 18} };
public:
    int getLevel() const { return level; }
    int getUpgradeCost() const { return (level < 3) ? table[level + 1].cost : -1; }
    int getRewardExp() const { return (level < 3) ? table[level + 1].rewardExp : 0; }
    void setLevel(int lvl) { level = lvl; }
    void upgrade() { if (level < 3) level++; }
    //[추가 필요] 기획서에 있던 사육 가능 마리 수(4, 7, 10)와 생산물 2배 확률 로직이 이곳에 추가되어야 함
};

// ==========================================
// 4. 농장 클래스 (수확량 담당)
// ==========================================
class Farm {
private:
    int level = 1;
    UpgradeInfo table[4] = { {0,0}, {0,0}, {600, 15}, {2000, 20} };
    //가격, exp는 위에서와 마찬가지로 임의로 지정된 값이므로 수정 가능

public:
    int getLevel() const { return level; }
    int getUpgradeCost() const { return (level < 3) ? table[level + 1].cost : -1; }
    int getRewardExp() const { return (level < 3) ? table[level + 1].rewardExp : 0; }
    
    // 기본 수확량(base)을 넣으면 레벨에 맞춰 뻥튀기해 줍니다. (3레벨이면 2배)
    int getHarvestYield(int base) const { return (level == 3) ? base * 2 : base; }
    void setLevel(int lvl) { level = lvl; }
    void upgrade() { if (level < 3) level++; }
    // [추가 필요] 기획서에 있던 경작 가능 타일 수(15, 30, 60) 제한 로직이 나중에 이곳에 추가되어야 함
};

// ==========================================
// 5. 빌딩 매니저 (위 4개의 건물을 관리하는 대장)
// ==========================================
class BuildingManager {
private:
    // 이 매니저는 4개의 건물을 각각 하나씩 몸속에 품고 태어남
    Residence residence;
    Storage storage;
    Barn barn;
    Farm farm;
public:
    BuildingManager() = default; // 기본 생성자 (특별히 해줄 초기화가 없어서 default로 넘김)

    // 외부에서 건축물 데이터 고치거나 쓰려할 때 건축물 내어주는 함수들
    Residence& getResidence() { return residence; }
    Storage& getStorage() { return storage; }
    Barn& getBarn() { return barn; }
    Farm& getFarm() { return farm; }

    // (const 버전) 이건 값을 바꾸지 않고 그냥 "읽기만" 할 때 안전하게 내어주는 함수입니다. 
    const Residence& getResidence() const { return residence; }
    const Storage& getStorage() const { return storage; }
    const Barn& getBarn() const { return barn; }
    const Farm& getFarm() const { return farm; }

    // 게임을 저장하고 불러올 때 쓸 함수들
    void save(std::ostream& out) const;
    void load(std::istream& in);
};