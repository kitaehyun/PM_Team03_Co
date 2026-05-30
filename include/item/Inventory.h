#pragma once

#include "item/Item.h"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

template <typename T>
class Inventory {
public:
    explicit Inventory(int maxSlots = 16);

    bool addItem(const T& item);
    bool canAddItem(const T& item) const;
    bool removeItem(const std::string& itemId, int quantity);
    bool hasItem(const std::string& itemId, int quantity) const;
    T* findItem(const std::string& itemId);
    const T* findItem(const std::string& itemId) const;
    int getTotalQuantity(const std::string& itemId) const;
    int getUsedSlots() const;
    int getMaxSlots() const;
    void setMaxSlots(int newMaxSlots);
    bool swapSlots(int indexA, int indexB);
    const std::vector<T>& getSlots() const;

    void print() const;

    void save(std::ostream& out) const;
    void load(std::istream& in);

private:
    static bool itemMatches(const T& item, const std::string& itemId);
    static bool addItemToSlots(std::vector<T>& targetSlots, int slotLimit, const T& item);
    void compactStacks();

    std::vector<T> slots;
    int maxSlots;
};

template <typename T>
inline Inventory<T>::Inventory(int maxSlots) : maxSlots(maxSlots > 0 ? maxSlots : 16) {}

template <typename T>
inline bool Inventory<T>::addItem(const T& item) {
    if (!canAddItem(item)) {
        return false;
    }

    return addItemToSlots(slots, maxSlots, item);
}

template <typename T>
inline bool Inventory<T>::canAddItem(const T& item) const {
    std::vector<T> simulatedSlots = slots;
    return addItemToSlots(simulatedSlots, maxSlots, item);
}

template <typename T>
inline bool Inventory<T>::removeItem(const std::string& itemId, int quantity) {
    if (quantity <= 0 || getTotalQuantity(itemId) < quantity) {
        return false;
    }

    int remaining = quantity;
    for (std::size_t i = 0; i < slots.size() && remaining > 0;) {
        T& slot = slots[i];
        if (!itemMatches(slot, itemId)) {
            ++i;
            continue;
        }

        const int removedQuantity = std::min(slot.getQuantity(), remaining);
        slot.setQuantity(slot.getQuantity() - removedQuantity);
        remaining -= removedQuantity;

        if (slot.getQuantity() == 0) {
            slots.erase(slots.begin() + static_cast<typename std::vector<T>::difference_type>(i));
        } else {
            ++i;
        }
    }

    compactStacks();
    return true;
}

template <typename T>
inline bool Inventory<T>::hasItem(const std::string& itemId, int quantity) const {
    return quantity > 0 && getTotalQuantity(itemId) >= quantity;
}

template <typename T>
inline T* Inventory<T>::findItem(const std::string& itemId) {
    for (T& slot : slots) {
        if (itemMatches(slot, itemId)) {
            return &slot;
        }
    }

    return nullptr;
}

template <typename T>
inline const T* Inventory<T>::findItem(const std::string& itemId) const {
    for (const T& slot : slots) {
        if (itemMatches(slot, itemId)) {
            return &slot;
        }
    }

    return nullptr;
}

template <typename T>
inline int Inventory<T>::getTotalQuantity(const std::string& itemId) const {
    int total = 0;
    for (const T& slot : slots) {
        if (itemMatches(slot, itemId)) {
            total += slot.getQuantity();
        }
    }

    return total;
}

template <typename T>
inline int Inventory<T>::getUsedSlots() const {
    return static_cast<int>(slots.size());
}

template <typename T>
inline int Inventory<T>::getMaxSlots() const {
    return maxSlots;
}

template <typename T>
inline void Inventory<T>::setMaxSlots(int newMaxSlots) {
    const int normalizedMaxSlots = newMaxSlots > 0 ? newMaxSlots : 1;
    maxSlots = std::max(maxSlots, std::max(normalizedMaxSlots, getUsedSlots()));
}

template <typename T>
inline bool Inventory<T>::swapSlots(int indexA, int indexB) {
    if (indexA < 0 || indexB < 0 ||
        indexA >= getUsedSlots() || indexB >= getUsedSlots()) {
        return false;
    }

    std::swap(slots[static_cast<std::size_t>(indexA)], slots[static_cast<std::size_t>(indexB)]);
    return true;
}

template <typename T>
inline const std::vector<T>& Inventory<T>::getSlots() const {
    return slots;
}

template <typename T>
inline void Inventory<T>::print() const {
    if (slots.empty()) {
        std::cout << "Inventory is empty. Slots: 0/" << maxSlots << "\n";
        return;
    }

    std::cout << "Inventory slots: " << getUsedSlots() << "/" << maxSlots << "\n";
    for (std::size_t i = 0; i < slots.size(); ++i) {
        const T& item = slots[i];
        std::cout << "- Slot " << i << ": " << item.getName()
                  << " [" << item.getId() << "]"
                  << " x" << item.getQuantity()
                  << "/" << item.getMaxStack()
                  << " (base price: " << item.getBasePrice() << ")\n";
    }
}

template <typename T>
inline void Inventory<T>::save(std::ostream& out) const {
    out << maxSlots << " " << slots.size() << "\n";
    for (const T& item : slots) {
        out << item << "\n";
    }
}

template <typename T>
inline void Inventory<T>::load(std::istream& in) {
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
        T item;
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

template <typename T>
inline bool Inventory<T>::itemMatches(const T& item, const std::string& itemId) {
    return item.getId() == itemId || item.getName() == itemId;
}

template <typename T>
inline void Inventory<T>::compactStacks() {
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
                slots.erase(slots.begin() + static_cast<typename std::vector<T>::difference_type>(j));
            } else {
                ++j;
            }
        }
    }
}

template <typename T>
inline bool Inventory<T>::addItemToSlots(std::vector<T>& targetSlots, int slotLimit, const T& item) {
    int remainingQuantity = item.getQuantity();
    if (remainingQuantity <= 0 || slotLimit < 0) {
        return false;
    }

    for (T& slot : targetSlots) {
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
        T newStack = item;
        newStack.setQuantity(stackQuantity);
        targetSlots.push_back(newStack);
        remainingQuantity -= stackQuantity;
    }

    return true;
}
