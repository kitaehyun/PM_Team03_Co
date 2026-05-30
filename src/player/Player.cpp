#include "player/Player.h"

#include <istream>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

namespace {
constexpr int MaxLevel = 20;

int clampLevel(int level) {
    if (level < 1) {
        return 1;
    }
    if (level > MaxLevel) {
        return MaxLevel;
    }

    return level;
}
}

Player::Player() : level(1), exp(0), money(5000), x(6), y(5) {
    updateInventoryCapacity();
    inventory.addItem(Item("fluorescent_radish_seed", "형광무씨앗", 5, 12, 10));
}

void Player::gainExp(int amount) {
    if (amount <= 0) {
        return;
    }

    if (isMaxLevel()) {
        exp = 0;
        return;
    }

    exp += amount;
    bool leveledUp = false;
    while (!isMaxLevel() && exp >= requiredExpForNextLevel()) {
        exp -= requiredExpForNextLevel();
        ++level;
        leveledUp = true;
    }

    level = clampLevel(level);
    if (isMaxLevel()) {
        exp = 0;
    }

    if (leveledUp) {
        updateInventoryCapacity();
    }
}

void Player::earnMoney(int amount) {
    if (amount > 0) {
        money += amount;
    }
}

bool Player::spendMoney(int amount) {
    if (amount < 0 || amount > money) {
        return false;
    }

    money -= amount;
    return true;
}

int Player::getLevel() const {
    return level;
}

int Player::getExp() const {
    return exp;
}

int Player::getMoney() const {
    return money;
}

int Player::getX() const {
    return x;
}

int Player::getY() const {
    return y;
}

int Player::requiredExpForNextLevel() const {
    if (isMaxLevel()) {
        return 0;
    }

    if (level <= 5) {
        return 100;
    }
    if (level <= 10) {
        return 200;
    }
    if (level <= 15) {
        return 300;
    }

    return 400;
}

bool Player::isMaxLevel() const {
    return level >= MaxLevel;
}

void Player::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}

void Player::move(int dx, int dy) {
    x += dx;
    y += dy;
}

Inventory& Player::getInventory() {
    return inventory;
}

const Inventory& Player::getInventory() const {
    return inventory;
}

int Player::getInventoryCapacity() const {
    int capacity = 8;
    if (level >= 5) {
        capacity += 2;
    }
    if (level >= 10) {
        capacity += 2;
    }
    if (level >= 15) {
        capacity += 2;
    }
    if (level >= 20) {
        capacity += 2;
    }

    return capacity;
}

void Player::updateInventoryCapacity() {
    inventory.setMaxSlots(getInventoryCapacity());
}

void Player::save(std::ostream& out) const {
    // Player format:
    // level exp money x y
    // followed by Inventory::save()
    out << level << ' ' << exp << ' ' << money << ' ' << x << ' ' << y << '\n';
    inventory.save(out);
}

void Player::load(std::istream& in) {
    std::string playerLine;
    std::getline(in >> std::ws, playerLine);

    std::istringstream lineStream(playerLine);
    std::vector<int> values;
    int value = 0;
    while (lineStream >> value) {
        values.push_back(value);
    }

    if (values.size() >= 3) {
        level = clampLevel(values[0]);
        exp = values[1] < 0 ? 0 : values[1];
        money = values[2];
    }

    if (isMaxLevel()) {
        exp = 0;
    }

    while (!isMaxLevel() && exp >= requiredExpForNextLevel()) {
        exp -= requiredExpForNextLevel();
        ++level;
    }

    if (isMaxLevel()) {
        exp = 0;
    }

    if (values.size() >= 5) {
        x = values[3];
        y = values[4];
    } else {
        x = 8;
        y = 6;
    }

    updateInventoryCapacity();
    inventory.load(in);
    updateInventoryCapacity();
}
