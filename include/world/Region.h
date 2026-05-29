#pragma once

#include "entity/Crop.h"
#include "entity/Livestock.h"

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
    Region(const std::string& name, int regionIndex);
    ~Region();

    Region(const Region& other);
    Region& operator=(const Region& other);

    void update();
    void removeHarvestedCrops();
    void removeDeadLivestock();

    bool isInside(int x, int y) const;
    char getTile(int x, int y) const;
    void setTile(int x, int y, char tile);
    void initializeDefaultTiles(int regionIndex);
    bool canMoveTo(int x, int y) const;
    bool canPlantAt(int x, int y) const;
    bool canPlaceLivestockAt(int x, int y) const;

    // 작물 관련
    Crop* getCropAt(int x, int y);
    const Crop* getCropAt(int x, int y) const;
    bool hasCropAt(int x, int y) const;
    virtual bool plantCropAt(int x, int y, Crop* crop);
    bool waterCropAt(int x, int y);
    virtual bool harvestCropAt(int x, int y, Player& player);
    void triggerDrought();

    // 가축 관련
    Livestock* getLivestockAt(int x, int y);
    const Livestock* getLivestockAt(int x, int y) const;
    bool hasLivestockAt(int x, int y) const;
    bool placeLivestockAt(int x, int y, Livestock* livestock);
    bool collectLivestockAt(int x, int y, Player& player);
    const std::map<std::string, Livestock*>& getLivestocks() const;
    void triggerPlague(); 

    // 타일 관련
    bool purifyTile(Player& player, int x, int y);
    bool tillTile(Player& player, int x, int y);
    bool buildLivestockPen(Player& player, int x, int y);  // 축사 건설

    // 오염도 관련
    int getPollutionLevel() const;
    void setPollutionLevel(int level);
    void reducePollution(int amount);

    const std::map<std::string, Crop*>& getCrops() const;
    const std::string& getName() const;

    void save(std::ostream& out) const;
    void load(std::istream& in);

protected:
    std::string name;
    std::vector<std::string> tiles;
    std::map<std::string, Crop*> crops;

private:
    static std::vector<std::string> createDefaultTiles();
    static std::vector<std::string> createDefaultTilesForRegion(int regionIndex);

    static int defaultRegionIndexForName(const std::string& name);
    std::string makePositionKey(int x, int y) const;
    void applyNamedTiles(int regionIndex);
    void clearCrops();
    void clearLivestocks();
    void copyFrom(const Region& other);

    std::map<std::string, Livestock*> livestocks;
    int pollutionLevel;
};
