#include "item/Item.h"

#include <cctype>
#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {
constexpr int DefaultMaxStack = 10;

std::string makeLegacyIdFromName(const std::string& name) {
    if (name == "Potato") {
        return "potato";
    }
    if (name == "Carrot") {
        return "carrot";
    }

    std::string id;
    for (char ch : name) {
        if (std::isspace(static_cast<unsigned char>(ch))) {
            id.push_back('_');
        } else {
            id.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
        }
    }

    return id;
}

int inferLegacyMaxStack(const std::string& itemId) {
    if (itemId == "baby_chicken") {
        return 1;
    }

    return DefaultMaxStack;
}
}

Item::Item() : id(""), name(""), quantity(0), basePrice(0), maxStack(DefaultMaxStack) {}

Item::Item(const std::string& name, int quantity, int basePrice)
    : id(makeLegacyIdFromName(name)),
      name(name),
      quantity(quantity),
      basePrice(basePrice),
      maxStack(inferLegacyMaxStack(id)) {}

Item::Item(const std::string& id, const std::string& name, int quantity, int basePrice)
    : id(id), name(name), quantity(quantity), basePrice(basePrice), maxStack(inferLegacyMaxStack(id)) {}

Item::Item(const std::string& id, const std::string& name, int quantity, int basePrice, int maxStack)
    : id(id), name(name), quantity(quantity), basePrice(basePrice), maxStack(maxStack > 0 ? maxStack : DefaultMaxStack) {}

const std::string& Item::getId() const {
    return id;
}

const std::string& Item::getName() const {
    return name;
}

int Item::getQuantity() const {
    return quantity;
}

int Item::getBasePrice() const {
    return basePrice;
}

int Item::getMaxStack() const {
    return maxStack;
}

void Item::setQuantity(int newQuantity) {
    quantity = newQuantity < 0 ? 0 : newQuantity;
}

void Item::setMaxStack(int newMaxStack) {
    maxStack = newMaxStack > 0 ? newMaxStack : DefaultMaxStack;
}

bool Item::canStackWith(const Item& other) const {
    return id == other.id && quantity < maxStack;
}

int Item::getRemainingStackSpace() const {
    if (quantity >= maxStack) {
        return 0;
    }

    return maxStack - quantity;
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
    return id == other.id;
}

bool Item::operator<(const Item& other) const {
    return id < other.id;
}

std::ostream& operator<<(std::ostream& os, const Item& item) {
    // Item format: itemId "display name" quantity basePrice maxStack
    os << item.id << ' ' << std::quoted(item.name) << ' '
       << item.quantity << ' ' << item.basePrice << ' ' << item.maxStack;
    return os;
}

std::istream& operator>>(std::istream& is, Item& item) {
    std::string line;
    std::getline(is >> std::ws, line);
    if (!is) {
        return is;
    }

    std::istringstream stream(line);
    std::string firstToken;
    stream >> firstToken;
    if (!stream) {
        is.setstate(std::ios::failbit);
        return is;
    }

    stream >> std::ws;
    if (stream.peek() == '"') {
        std::string displayName;
        int quantity = 0;
        int basePrice = 0;
        int maxStack = inferLegacyMaxStack(firstToken);
        stream >> std::quoted(displayName) >> quantity >> basePrice;
        if (!stream) {
            is.setstate(std::ios::failbit);
            return is;
        }
        stream >> maxStack;

        item.id = firstToken;
        item.name = displayName;
        item.quantity = quantity;
        item.basePrice = basePrice;
        item.maxStack = maxStack > 0 ? maxStack : inferLegacyMaxStack(firstToken);
        return is;
    }

    std::vector<std::string> tokens{firstToken};
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }

    try {
        if (tokens.size() >= 4) {
            item.id = tokens[0];
            item.name = tokens[1];
            item.quantity = std::stoi(tokens[2]);
            item.basePrice = std::stoi(tokens[3]);
            item.maxStack = tokens.size() >= 5 ? std::stoi(tokens[4]) : inferLegacyMaxStack(item.id);
            if (item.maxStack <= 0) {
                item.maxStack = inferLegacyMaxStack(item.id);
            }
            return is;
        }

        if (tokens.size() == 3) {
            item.id = makeLegacyIdFromName(tokens[0]);
            item.name = tokens[0];
            item.quantity = std::stoi(tokens[1]);
            item.basePrice = std::stoi(tokens[2]);
            item.maxStack = inferLegacyMaxStack(item.id);
            return is;
        }
    } catch (const std::exception&) {
        is.setstate(std::ios::failbit);
        return is;
    }

    is.setstate(std::ios::failbit);
    return is;
}
