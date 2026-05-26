#pragma once

#include "entity/Crop.h"
#include "Pollution/SoilPollution/SoilPollutionManager.hpp"

#include <iosfwd>
#include <map>
#include <string>
#include <vector>

class Player;

class Region {
public:
    static constexpr int Width = 17;
    static constexpr int Height = 13;

    Region();
    Region(const std::string& name);
    ~Region();

    Region(const Region& other);
    Region& operator=(const Region& other);

    void update();
    void removeHarvestedCrops();

    bool isInside(int x, int y) const;
    char getTile(int x, int y) const;
    void setTile(int x, int y, char tile);
    bool canMoveTo(int x, int y) const;
    bool canPlantAt(int x, int y) const;

    Crop* getCropAt(int x, int y);
    const Crop* getCropAt(int x, int y) const;
    bool hasCropAt(int x, int y) const;
    bool plantCropAt(int x, int y, Crop* crop);
    bool waterCropAt(int x, int y);
    bool harvestCropAt(int x, int y, Player& player);

    bool purifyTile(Player& player, int x, int y);
    bool tillTile(Player& player, int x, int y);

    const std::map<std::string, Crop*>& getCrops() const;

    const std::string& getName() const;

    void save(std::ostream& out) const;
    void load(std::istream& in);

    // Add Pollution-things
    bool isSoilCleanAt(int x, int y) const;
    Pollution getSoilPollutionValueAt(int x, int y) const;
    std::string getSoilPollutionStageAt(int x, int y) const;

    SoilPollution * getSoilPollutionAt(int x, int y);
    const SoilPollution* getSoilPollutionAt(int x, int y) const;

private:
    static std::vector<std::string> createDefaultTiles();

    std::string makePositionKey(int x, int y) const;
    void applyNamedTiles();
    void clearCrops();
    void copyFrom(const Region& other);

    std::string name;
    std::vector<std::string> tiles;
    std::map<std::string, Crop*> crops;

    // Add Pollution-things
    void initSoilPollutionFromTiles();
    SoilPollutionManager spManager;
};
