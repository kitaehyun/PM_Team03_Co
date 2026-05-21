#pragma once

#include "entity/Entity.h"
#include "item/Item.h"

class Crop : public Entity {
public:
    Crop();
    Crop(const std::string& name, int growthTime, int basePrice);

    void update() override;
    void interact(Player& player) override;

    void water();
    bool isHarvestable() const;
    bool isHarvested() const;
    Item harvest();

    int getGrowthTime() const;
    int getCurrentGrowth() const;
    int getBasePrice() const;
    bool isWatered() const;

    void save(std::ostream& out) const override;
    void load(std::istream& in) override;

private:
    static int nextId;

    int growthTime;
    int currentGrowth;
    int basePrice;
    bool watered;
    bool harvested;
};
