#pragma once

#include <iosfwd>
#include <string>

class Item {
public:
    Item();
    Item(const std::string& name, int quantity, int basePrice);
    Item(const std::string& id, const std::string& name, int quantity, int basePrice);
    Item(const std::string& id, const std::string& name, int quantity, int basePrice, int maxStack);

    const std::string& getId() const;
    const std::string& getName() const;
    int getQuantity() const;
    int getBasePrice() const;
    int getMaxStack() const;

    void setQuantity(int quantity);
    void setMaxStack(int maxStack);
    bool canStackWith(const Item& other) const;
    int getRemainingStackSpace() const;

    void addQuantity(int amount);
    bool removeQuantity(int amount);

    bool operator==(const Item& other) const;
    bool operator<(const Item& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Item& item);
    friend std::istream& operator>>(std::istream& is, Item& item);

private:
    std::string id;
    std::string name;
    int quantity;
    int basePrice;
    int maxStack;
};
