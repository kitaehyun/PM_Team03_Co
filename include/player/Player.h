#pragma once

#include "item/Inventory.h"
#include "item/Item.h"

#include <iosfwd>

class Player {
public:
    Player();

    void gainExp(int amount);
    void earnMoney(int amount);
    bool spendMoney(int amount);

    int getLevel() const;
    int getExp() const;
    int getMoney() const;
    int getX() const;
    int getY() const;
    int requiredExpForNextLevel() const;
    bool isMaxLevel() const;

    void setPosition(int x, int y);
    void move(int dx, int dy);

    Inventory<Item>& getInventory();
    const Inventory<Item>& getInventory() const;

    int getInventoryCapacity() const;
    void updateInventoryCapacity();

    void save(std::ostream& out) const;
    void load(std::istream& in);

private:
    int level;
    int exp;
    int money;
    int x;
    int y;
    Inventory<Item> inventory;
};
