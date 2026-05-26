#pragma once

#include <string>
#include <vector>

enum class ItemType {
    Seed,
    CropProduct,
    AnimalProduct,
    PurificationItem,
    BuildingUpgradeItem,
    BabyAnimal,
    Misc
};

struct ItemData {
    std::string id;
    std::string name;
    ItemType type;
    int baseBuyPrice;
    int baseSellPrice;
    int requiredLevel;
    int maxStack;
};

class ItemDatabase {
public:
    ItemDatabase();

    const ItemData* findItem(const std::string& id) const;
    std::vector<ItemData> getItemsByType(ItemType type) const;
    const std::vector<ItemData>& getAllItems() const;

private:
    std::vector<ItemData> items;
};
