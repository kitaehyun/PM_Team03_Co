#pragma once

#include "item/Item.h"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

class Inventory {
public:
    explicit Inventory(int maxSlots = 8);

    bool addItem(const Item& item);
    bool canAddItem(const Item& item) const;
    bool removeItem(const std::string& itemId, int quantity);
    bool hasItem(const std::string& itemId, int quantity) const;
    Item* findItem(const std::string& itemId);
    const Item* findItem(const std::string& itemId) const;
    int getTotalQuantity(const std::string& itemId) const;
    int getUsedSlots() const;
    int getMaxSlots() const;
    void setMaxSlots(int newMaxSlots);
    bool swapSlots(int indexA, int indexB);
    const std::vector<Item>& getSlots() const;

    void print() const;

    void save(std::ostream& out) const;
    void load(std::istream& in);

private:
    static bool itemMatches(const Item& item, const std::string& itemId);
    static bool addItemToSlots(std::vector<Item>& targetSlots, int slotLimit, const Item& item);
    void compactStacks();

    std::vector<Item> slots;
    int maxSlots;
};

inline Inventory::Inventory(int maxSlots) : maxSlots(maxSlots > 0 ? maxSlots : 8) {}

inline bool Inventory::addItem(const Item& item) {
    if (!canAddItem(item)) {
        return false;
    }

    return addItemToSlots(slots, maxSlots, item);
}

inline bool Inventory::canAddItem(const Item& item) const {
    std::vector<Item> simulatedSlots = slots;
    return addItemToSlots(simulatedSlots, maxSlots, item);
}

inline bool Inventory::removeItem(const std::string& itemId, int quantity) {
    if (quantity <= 0 || getTotalQuantity(itemId) < quantity) {
        return false;
    }

    int remaining = quantity;
    for (std::size_t i = 0; i < slots.size() && remaining > 0;) {
        Item& slot = slots[i];
        if (!itemMatches(slot, itemId)) {
            ++i;
            continue;
        }

        const int removedQuantity = std::min(slot.getQuantity(), remaining);
        slot.setQuantity(slot.getQuantity() - removedQuantity);
        remaining -= removedQuantity;

        if (slot.getQuantity() == 0) {
            slots.erase(slots.begin() + static_cast<std::vector<Item>::difference_type>(i));
        } else {
            ++i;
        }
    }

    compactStacks();
    return true;
}

inline bool Inventory::hasItem(const std::string& itemId, int quantity) const {
    return quantity > 0 && getTotalQuantity(itemId) >= quantity;
}

inline Item* Inventory::findItem(const std::string& itemId) {
    for (Item& slot : slots) {
        if (itemMatches(slot, itemId)) {
            return &slot;
        }
    }

    return nullptr;
}

inline const Item* Inventory::findItem(const std::string& itemId) const {
    for (const Item& slot : slots) {
        if (itemMatches(slot, itemId)) {
            return &slot;
        }
    }

    return nullptr;
}

inline int Inventory::getTotalQuantity(const std::string& itemId) const {
    int total = 0;
    for (const Item& slot : slots) {
        if (itemMatches(slot, itemId)) {
            total += slot.getQuantity();
        }
    }

    return total;
}

inline int Inventory::getUsedSlots() const {
    return static_cast<int>(slots.size());
}

inline int Inventory::getMaxSlots() const {
    return maxSlots;
}

inline void Inventory::setMaxSlots(int newMaxSlots) {
    const int normalizedMaxSlots = newMaxSlots > 0 ? newMaxSlots : 1;
    maxSlots = std::max(maxSlots, std::max(normalizedMaxSlots, getUsedSlots()));
}

inline bool Inventory::swapSlots(int indexA, int indexB) {
    if (indexA < 0 || indexB < 0 ||
        indexA >= getUsedSlots() || indexB >= getUsedSlots()) {
        return false;
    }

    std::swap(slots[static_cast<std::size_t>(indexA)], slots[static_cast<std::size_t>(indexB)]);
    return true;
}

inline const std::vector<Item>& Inventory::getSlots() const {
    return slots;
}

inline void Inventory::print() const {
    if (slots.empty()) {
        std::cout << "Inventory is empty. Slots: 0/" << maxSlots << "\n";
        return;
    }

    std::cout << "Inventory slots: " << getUsedSlots() << "/" << maxSlots << '\n';
    for (std::size_t i = 0; i < slots.size(); ++i) {
        const Item& item = slots[i];
        std::cout << "- Slot " << i << ": " << item.getName()
                  << " [" << item.getId() << "]"
                  << " x" << item.getQuantity()
                  << "/" << item.getMaxStack()
                  << " (base price: " << item.getBasePrice() << ")\n";
    }
}

inline void Inventory::save(std::ostream& out) const {
    // Inventory format:
    // maxSlots slotCount
    // itemId "item name" quantity basePrice maxStack
    out << maxSlots << ' ' << slots.size() << '\n';
    for (const Item& item : slots) {
        out << item << '\n';
    }
}

inline void Inventory::load(std::istream& in) {
    slots.clear();

    std::string headerLine;
    std::getline(in >> std::ws, headerLine);

    std::istringstream header(headerLine);
    std::vector<int> values;
    int value = 0;
    while (header >> value) {
        values.push_back(value);
    }

    if (values.empty()) {
        in.setstate(std::ios::failbit);
        return;
    }

    bool slotFormat = false;
    std::size_t itemCount = 0;
    if (values.size() >= 2) {
        setMaxSlots(values[0]);
        itemCount = static_cast<std::size_t>(values[1]);
        if (static_cast<int>(itemCount) > maxSlots) {
            setMaxSlots(static_cast<int>(itemCount));
        }
        slotFormat = true;
    } else {
        itemCount = static_cast<std::size_t>(values[0]);
    }

    for (std::size_t i = 0; i < itemCount; ++i) {
        Item item;
        in >> item;
        if (!in) {
            return;
        }

        if (slotFormat) {
            if (item.getQuantity() > 0 && getUsedSlots() < maxSlots) {
                slots.push_back(item);
            }
        } else if (!addItem(item)) {
            in.setstate(std::ios::failbit);
            return;
        }
    }
}

inline bool Inventory::itemMatches(const Item& item, const std::string& itemId) {
    return item.getId() == itemId || item.getName() == itemId;
}

inline void Inventory::compactStacks() {
    for (std::size_t i = 0; i < slots.size(); ++i) {
        for (std::size_t j = i + 1; j < slots.size();) {
            if (!slots[i].canStackWith(slots[j])) {
                ++j;
                continue;
            }

            const int movedQuantity = std::min(slots[i].getRemainingStackSpace(), slots[j].getQuantity());
            slots[i].addQuantity(movedQuantity);
            slots[j].setQuantity(slots[j].getQuantity() - movedQuantity);

            if (slots[j].getQuantity() == 0) {
                slots.erase(slots.begin() + static_cast<std::vector<Item>::difference_type>(j));
            } else {
                ++j;
            }
        }
    }
}

inline bool Inventory::addItemToSlots(std::vector<Item>& targetSlots, int slotLimit, const Item& item) {
    int remainingQuantity = item.getQuantity();
    if (remainingQuantity <= 0 || slotLimit < 0) {
        return false;
    }

    for (Item& slot : targetSlots) {
        if (!slot.canStackWith(item)) {
            continue;
        }

        const int addedQuantity = std::min(slot.getRemainingStackSpace(), remainingQuantity);
        slot.addQuantity(addedQuantity);
        remainingQuantity -= addedQuantity;

        if (remainingQuantity == 0) {
            return true;
        }
    }

    while (remainingQuantity > 0) {
        if (static_cast<int>(targetSlots.size()) >= slotLimit) {
            return false;
        }

        const int stackQuantity = std::min(std::max(item.getMaxStack(), 1), remainingQuantity);
        Item newStack = item;
        newStack.setQuantity(stackQuantity);
        targetSlots.push_back(newStack);
        remainingQuantity -= stackQuantity;
    }

    return true;
}
