#include "entity/BuildingManager.h"
#include "entity/Livestock.h"
#include <istream> 
#include <ostream>

// ==========================================
// 게임 저장하기 (Save)
// ==========================================

void BuildingManager::save(std::ostream& out) const {
    // 파일에 각 건물의 레벨을 띄어쓰기(' ')로 구분해서 한 줄로 쭈르륵 적습니다.
    // 예: 거주지1 저장고1 축사1 농장1 이라면 메모장에 "1 1 1 1\n" 이렇게 적힙니다.
    out << residence.getLevel() << ' '
        << storage.getLevel() << ' '
        << barn.getLevel() << ' '
        << farm.getLevel() << '\n';
}

// ==========================================
// 게임 불러오기 (Load)
// ==========================================

void BuildingManager::load(std::istream& in) {
    int r, s, b, f; // 각각 거주지(r), 저장고(s), 축사(b), 농장(f)의 레벨을 임시로 담을 바구니입니다.
    
    // 파일에서 숫자 4개를 순서대로 읽어서 r, s, b, f 바구니에 차례대로 담는 데 성공했다면?
    if (in >> r >> s >> b >> f) {
        // 성공했으니 각 건물의 레벨을 읽어온 숫자로 덮어씌웁니다! (세이브 데이터 복구)
        residence.setLevel(r);
        storage.setLevel(s);
        barn.setLevel(b);
        farm.setLevel(f);
    }
}

// ==========================================
// Barn 함수 구현
// ==========================================

void Barn::update() {
    // Barn::animals is the official livestock store; advance only these animals.
    for (auto* animal : animals) {
        if (animal != nullptr) {
            animal->update();
        }
    }
}

void Barn::triggerPlague() {
    for (auto* animal : animals) {
        if (animal != nullptr && !animal->isDead()) {
            animal->kill();
        }
    }
}

void Barn::save(std::ostream& out) const {
    out << level << '\n';
    out << animals.size() << '\n';
    for (const auto* animal : animals) {
        if (animal != nullptr) {
            animal->save(out);
        }
    }
}

void Barn::load(std::istream& in) {
    in >> level;
    clearAnimals();
    
    std::size_t animalCount = 0;
    in >> animalCount;
    
    for (std::size_t i = 0; i < animalCount; ++i) {
        Livestock* animal = new Livestock();
        animal->load(in);
        if (in) {
            animals.push_back(animal);
        } else {
            delete animal;
            break;
        }
    }
}

void Barn::clearAnimals() {
    for (auto* animal : animals) {
        delete animal;
    }
    animals.clear();
}
