#pragma once

#include <iostream>
#include <map>
#include <string>

template <typename T>
class Inventory {
public:
    void addItem(const T& item);
    bool removeItem(const std::string& name, int quantity);
    bool hasItem(const std::string& name, int quantity) const;
    T* findItem(const std::string& name);
    const T* findItem(const std::string& name) const;

    void print() const;

    std::size_t getUsedSlots() const;

    void save(std::ostream& out) const;
    void load(std::istream& in);
    
    const std::map<std::string, T>& getItemMap() const { return items; }


private:
    std::map<std::string, T> items;
};

template <typename T>
void Inventory<T>::addItem(const T& item) {
    const std::string key = item.getId().empty() ? item.getName() : item.getId();
    auto found = items.find(key);
    if (found != items.end()) {
        found->second.addQuantity(item.getQuantity());
        return;
    }

    items[key] = item;
}

template <typename T>
bool Inventory<T>::removeItem(const std::string& name, int quantity) {
    auto found = items.find(name);
    if (found == items.end()) {
        for (auto it = items.begin(); it != items.end(); ++it) {
            if (it->second.getId() == name || it->second.getName() == name) {
                found = it;
                break;
            }
        }
    }

    if (found == items.end()) {
        return false;
    }

    if (!found->second.removeQuantity(quantity)) {
        return false;
    }

    if (found->second.getQuantity() == 0) {
        items.erase(found);
    }

    return true;
}

template <typename T>
bool Inventory<T>::hasItem(const std::string& name, int quantity) const {
    const T* item = findItem(name);
    return item != nullptr && item->getQuantity() >= quantity;
}

template <typename T>
T* Inventory<T>::findItem(const std::string& name) {
    auto found = items.find(name);
    if (found != items.end()) {
        return &found->second;
    }

    for (auto& pair : items) {
        if (pair.second.getId() == name || pair.second.getName() == name) {
            return &pair.second;
        }
    }

    return nullptr;
}

template <typename T>
const T* Inventory<T>::findItem(const std::string& name) const {
    auto found = items.find(name);
    if (found != items.end()) {
        return &found->second;
    }

    for (const auto& pair : items) {
        if (pair.second.getId() == name || pair.second.getName() == name) {
            return &pair.second;
        }
    }

    return nullptr;
}

template <typename T>
void Inventory<T>::print() const {
    if (items.empty()) {
        std::cout << "Inventory is empty.\n";
        return;
    }

    for (const auto& pair : items) {
        std::cout << "- " << pair.second.getName()
                  << " [" << pair.second.getId() << "]"
                  << " x" << pair.second.getQuantity()
                  << "/" << pair.second.getMaxStack()
                  << " (base price: " << pair.second.getBasePrice() << ")\n";
    }
}

template <typename T>
std::size_t Inventory<T>::getUsedSlots() const {
    return items.size();
}



template <typename T>
void Inventory<T>::save(std::ostream& out) const {
    out << items.size() << '\n';
    for (const auto& pair : items) {
        out << pair.second << '\n';
    }
}

template <typename T>
void Inventory<T>::load(std::istream& in) {
    items.clear();

    std::size_t itemCount = 0;
    in >> itemCount;

    for (std::size_t i = 0; i < itemCount; ++i) {
        T item;
        in >> item;
        if (in) {
            addItem(item);
        }
    }
}
