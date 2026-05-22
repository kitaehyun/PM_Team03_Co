#pragma once

#include <iosfwd>
#include <string>

class Item {
public:
    Item();
    Item(const std::string& name, int quantity, int basePrice);

    const std::string& getName() const;
    int getQuantity() const;
    int getBasePrice() const;

    void addQuantity(int amount);
    bool removeQuantity(int amount);

    bool operator==(const Item& other) const;
    bool operator<(const Item& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Item& item);
    friend std::istream& operator>>(std::istream& is, Item& item);

private:
    std::string name;
    int quantity;
    int basePrice;
};
