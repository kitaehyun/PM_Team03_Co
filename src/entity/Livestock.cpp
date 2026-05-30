#include "entity/Livestock.h"
#include "entity/LivestockData.h"
#include "player/Player.h"

#include <istream>
#include <ostream>

int Livestock::nextId = 1;

Livestock::Livestock()
    : Entity(0, ""), daysSinceLastCollection(0), dead(false) {}

Livestock::Livestock(const LivestockType& type)
    : Entity(nextId++, type.name),
      livestockType(type),
      daysSinceLastCollection(0),
      dead(false) {}

void Livestock::update() {
    if (!dead) {
        ++daysSinceLastCollection;
    }
}

void Livestock::checkPollution(int currentPollution) {
    if (!dead && currentPollution > livestockType.maxPollution) {
        dead = true;
    }
}

void Livestock::interact(Player& player) {
    if (isReadyToCollect()) {
        Item product = collect();
        player.getInventory().addItem(product);
        player.gainExp(getCollectExp());
    }
}

bool Livestock::isReadyToCollect() const {
    return !dead && daysSinceLastCollection >= livestockType.productionTime;
}

bool Livestock::isDead() const {
    return dead;
}

Item Livestock::collect() {
    if (!isReadyToCollect()) {
        return Item();
    }

    daysSinceLastCollection = 0;
    // 생산품 가격은 가축 구매가의 20%로 설정
    int productPrice = static_cast<int>(livestockType.price * 0.2);
    return Item(livestockType.product, 1, productPrice);
}

const std::string& Livestock::getProductName() const {
    return livestockType.product;
}

int Livestock::getProductionTime() const {
    return livestockType.productionTime;
}

int Livestock::getDaysSinceLastCollection() const {
    return daysSinceLastCollection;
}

int Livestock::getMaxPollution() const {
    return livestockType.maxPollution;
}

int Livestock::getUnlockLevel() const {
    return livestockType.unlockLevel;
}

int Livestock::getPrice() const {
    return livestockType.price;
}

int Livestock::getCollectExp() const {
    return livestockType.collectExp;
}

void Livestock::save(std::ostream& out) const {
    out << id << ' ' << name << ' '
        << daysSinceLastCollection << ' ' << dead << '\n';
}

void Livestock::load(std::istream& in) {
    in >> id >> name >> daysSinceLastCollection >> dead;

    const LivestockType* lt = findLivestockType(name);
    if (lt != nullptr) {
        livestockType = *lt;
    }

    if (id >= nextId) {
        nextId = id + 1;
    }
}

void Livestock::kill() {
    dead = true;
}
