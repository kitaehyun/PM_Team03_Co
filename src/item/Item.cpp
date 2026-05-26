#include "item/Item.h"

#include <iostream>

Item::Item() : name(""), quantity(0), basePrice(0) {}

Item::Item(const std::string& name, int quantity, int basePrice)
    : name(name), quantity(quantity), basePrice(basePrice) {}

const std::string& Item::getName() const {
    return name;
}

int Item::getQuantity() const {
    return quantity;
}

int Item::getBasePrice() const {
    return basePrice;
}

void Item::addQuantity(int amount) {
    if (amount > 0) {
        quantity += amount;
    }
}

bool Item::removeQuantity(int amount) {
    if (amount <= 0 || amount > quantity) {
        return false;
    }

    quantity -= amount;
    return true;
}

bool Item::operator==(const Item& other) const {
    return name == other.name;
}

bool Item::operator<(const Item& other) const {
    return name < other.name;
}

std::ostream& operator<<(std::ostream& os, const Item& item) {
    os << item.name << ' ' << item.quantity << ' ' << item.basePrice;
    return os;
}

std::istream& operator>>(std::istream& is, Item& item) {
    is >> item.name >> item.quantity >> item.basePrice;
    return is;
}
