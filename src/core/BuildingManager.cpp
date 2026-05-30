#include "entity/BuildingManager.h"
#include "entity/Livestock.h"
#include <istream> 
#include <ostream>
#include <string>

// ==========================================
// 게임 저장하기 (Save)
// ==========================================

void BuildingManager::save(std::ostream& out) const {
    out << "[RESIDENCE]\n";
    residence.save(out);

    out << "[STORAGE]\n";
    storage.save(out);

    out << "[BARN]\n";
    barn.save(out);

    out << "[FARM]\n";
    farm.save(out);
}

// ==========================================
// 게임 불러오기 (Load)
// ==========================================

void BuildingManager::load(std::istream& in) {
    residenceExpRemainder = 0.0;
    std::string marker;

    if (!(in >> marker) || marker != "[RESIDENCE]") {
        in.setstate(std::ios::failbit);
        return;
    }
    residence.load(in);

    if (!(in >> marker) || marker != "[STORAGE]") {
        in.setstate(std::ios::failbit);
        return;
    }
    storage.load(in);

    if (!(in >> marker) || marker != "[BARN]") {
        in.setstate(std::ios::failbit);
        return;
    }
    barn.load(in);

    if (!(in >> marker) || marker != "[FARM]") {
        in.setstate(std::ios::failbit);
        return;
    }
    farm.load(in);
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

int Barn::removeDeadAnimals() {
    int removedCount = 0;
    for (auto it = animals.begin(); it != animals.end();) {
        Livestock* animal = *it;
        if (animal == nullptr || animal->isDead()) {
            delete animal;
            it = animals.erase(it);
            ++removedCount;
        } else {
            ++it;
        }
    }

    return removedCount;
}

bool Barn::removeAnimalAt(std::size_t index) {
    if (index >= animals.size()) {
        return false;
    }

    delete animals[index];
    animals.erase(animals.begin() + static_cast<std::vector<Livestock*>::difference_type>(index));
    return true;
}
