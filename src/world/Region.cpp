#include "world/Region.h"

#include "player/Player.h"

#include <algorithm>
#include <istream>
#include <ostream>
#include <string>
#include <vector>

namespace {
constexpr int PurifyCost = 25;
constexpr int LivestockPenCost = 100;
constexpr int PurifyExp = 10;
constexpr int TillExp = 2;

constexpr int WorldGridWidth = 3;
constexpr int WorldGridHeight = 3;
}

Region::Region()
    : name("Unnamed_Region"),
      tiles(createDefaultTiles()),
      pollutionLevel(80) {
    applyNamedTiles(defaultRegionIndexForName(name));
}

Region::Region(const std::string& name)
    : name(name),
      tiles(createDefaultTilesForRegion(defaultRegionIndexForName(name))),
      pollutionLevel(80) {
    applyNamedTiles(defaultRegionIndexForName(name));
}

Region::Region(const std::string& name, int regionIndex)
    : name(name),
      tiles(createDefaultTilesForRegion(regionIndex)),
      pollutionLevel(80) {
    applyNamedTiles(regionIndex);
}

Region::~Region() {
    clearCrops();
    clearLivestocks();
}

Region::Region(const Region& other) {
    copyFrom(other);
}

Region& Region::operator=(const Region& other) {
    if (this != &other) {
        clearCrops();
        clearLivestocks();
        copyFrom(other);
    }
    return *this;
}

void Region::update() {
    for (auto& pair : crops) {
        if (pair.second != nullptr) {
            pair.second->update();
            pair.second->checkPollution(pollutionLevel);
        }
    }

    for (auto& pair : livestocks) {
        if (pair.second != nullptr) {
            pair.second->update();
            pair.second->checkPollution(pollutionLevel);
        }
    }
}

void Region::removeHarvestedCrops() {
    for (auto it = crops.begin(); it != crops.end();) {
        Crop* crop = it->second;
        if (crop == nullptr || crop->isHarvested()) {
            delete crop;
            it = crops.erase(it);
        } else {
            ++it;
        }
    }
}

void Region::removeDeadLivestock() {
    for (auto it = livestocks.begin(); it != livestocks.end();) {
        Livestock* livestock = it->second;
        if (livestock == nullptr || livestock->isDead()) {
            delete livestock;
            it = livestocks.erase(it);
        } else {
            ++it;
        }
    }
}

bool Region::isInside(int x, int y) const {
    return x >= 0 && x < Width && y >= 0 && y < Height;
}

char Region::getTile(int x, int y) const {
    if (!isInside(x, y)) {
        return 'R';
    }

    return tiles[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)];
}

void Region::setTile(int x, int y, char tile) {
    if (isInside(x, y)) {
        tiles[static_cast<std::size_t>(y)][static_cast<std::size_t>(x)] = tile;
    }
}

void Region::initializeDefaultTiles(int regionIndex) {
    tiles = createDefaultTilesForRegion(regionIndex);
    applyNamedTiles(regionIndex);
}

bool Region::canMoveTo(int x, int y) const {
    if (!isInside(x, y)) {
        return false;
    }

    const char tile = getTile(x, y);
    return tile != 'W' && tile != 'R';
}

bool Region::canPlantAt(int x, int y) const {
    return isInside(x, y) && getTile(x, y) == 'F' && !hasCropAt(x, y);
}

bool Region::canPlaceLivestockAt(int x, int y) const {
    return isInside(x, y) && getTile(x, y) == 'L' && !hasLivestockAt(x, y);
}

Crop* Region::getCropAt(int x, int y) {
    auto found = crops.find(makePositionKey(x, y));
    return found == crops.end() ? nullptr : found->second;
}

const Crop* Region::getCropAt(int x, int y) const {
    auto found = crops.find(makePositionKey(x, y));
    return found == crops.end() ? nullptr : found->second;
}

bool Region::hasCropAt(int x, int y) const {
    return getCropAt(x, y) != nullptr;
}

bool Region::plantCropAt(int x, int y, Crop* crop) {
    if (crop == nullptr) {
        return false;
    }

    if (!canPlantAt(x, y)) {
        delete crop;
        return false;
    }

    crops[makePositionKey(x, y)] = crop;
    return true;
}

bool Region::waterCropAt(int x, int y) {
    Crop* crop = getCropAt(x, y);
    if (crop == nullptr || crop->isHarvested()) {
        return false;
    }

    crop->water();
    return true;
}

bool Region::harvestCropAt(int x, int y, Player& player) {
    const std::string key = makePositionKey(x, y);
    auto found = crops.find(key);
    if (found == crops.end() || found->second == nullptr) {
        return false;
    }

    Crop* crop = found->second;
    if (!crop->isHarvestable() && !crop->isContaminated()) {
        return false;
    }
    if (crop->isHarvested()) {
        return false;
    }

    Item harvestedItem = crop->harvest();
    if (harvestedItem.getQuantity() > 0) {
        if (!player.getInventory().canAddItem(harvestedItem)) {
            return false;
        }

        player.getInventory().addItem(harvestedItem);
        if (!crop->isContaminated()) {
            player.gainExp(crop->getHarvestExp());
        }
    }

    delete crop;
    crops.erase(found);
    return true;
}

void Region::triggerDrought() {
    for (auto& pair : crops) {
        if (pair.second != nullptr && !pair.second->isHarvested()) {
            pair.second->wither();
        }
    }
}

Livestock* Region::getLivestockAt(int x, int y) {
    auto found = livestocks.find(makePositionKey(x, y));
    return found == livestocks.end() ? nullptr : found->second;
}

const Livestock* Region::getLivestockAt(int x, int y) const {
    auto found = livestocks.find(makePositionKey(x, y));
    return found == livestocks.end() ? nullptr : found->second;
}

bool Region::hasLivestockAt(int x, int y) const {
    return getLivestockAt(x, y) != nullptr;
}

bool Region::placeLivestockAt(int x, int y, Livestock* livestock) {
    if (livestock == nullptr) {
        return false;
    }

    if (!canPlaceLivestockAt(x, y)) {
        delete livestock;
        return false;
    }

    livestocks[makePositionKey(x, y)] = livestock;
    return true;
}

bool Region::collectLivestockAt(int x, int y, Player& player) {
    Livestock* livestock = getLivestockAt(x, y);
    if (livestock == nullptr || livestock->isDead() || !livestock->isReadyToCollect()) {
        return false;
    }

    Item product = livestock->collect();
    if (product.getQuantity() > 0) {
        if (!player.getInventory().canAddItem(product)) {
            return false;
        }

        player.getInventory().addItem(product);
        player.gainExp(8);
    }

    return true;
}

const std::map<std::string, Livestock*>& Region::getLivestocks() const {
    return livestocks;
}

void Region::triggerPlague() {
    for (auto& pair : livestocks) {
        if (pair.second != nullptr && !pair.second->isDead()) {
            pair.second->kill();
        }
    }
}

bool Region::purifyTile(Player& player, int x, int y) {
    if (!isInside(x, y) || getTile(x, y) != 'P') {
        return false;
    }

    if (!player.spendMoney(PurifyCost)) {
        return false;
    }

    setTile(x, y, 'C');
    player.gainExp(PurifyExp);
    reducePollution(5);
    return true;
}

bool Region::tillTile(Player& player, int x, int y) {
    if (!isInside(x, y) || getTile(x, y) != 'C' || hasCropAt(x, y)) {
        return false;
    }

    setTile(x, y, 'F');
    player.gainExp(TillExp);
    return true;
}

bool Region::buildLivestockPen(Player& player, int x, int y) {
    if (!isInside(x, y) || getTile(x, y) != 'C') {
        return false;
    }
    if (!player.spendMoney(LivestockPenCost)) {
        return false;
    }

    setTile(x, y, 'L');
    player.gainExp(5);
    return true;
}

int Region::getPollutionLevel() const {
    return pollutionLevel;
}

void Region::setPollutionLevel(int level) {
    pollutionLevel = std::max(0, std::min(200, level));
}

void Region::reducePollution(int amount) {
    pollutionLevel = std::max(0, pollutionLevel - amount);
}

const std::map<std::string, Crop*>& Region::getCrops() const {
    return crops;
}

const std::string& Region::getName() const {
    return name;
}

void Region::save(std::ostream& out) const {
    out << "[REGION]\n";
    out << name << "\n";
    out << pollutionLevel << "\n";
    out << Width << " " << Height << "\n";
    for (const std::string& row : tiles) {
        out << row << "\n";
    }

    std::size_t savedCropCount = 0;
    for (const auto& pair : crops) {
        if (pair.second != nullptr) {
            ++savedCropCount;
        }
    }

    out << "[CROPS]\n";
    out << savedCropCount << "\n";
    for (const auto& pair : crops) {
        if (pair.second == nullptr) continue;
        const std::string& key = pair.first;
        const std::size_t comma = key.find(',');
        const int x = std::stoi(key.substr(0, comma));
        const int y = std::stoi(key.substr(comma + 1));
        out << x << " " << y << " ";
        pair.second->save(out);
    }

    out << "[LIVESTOCKS]\n";
    out << livestocks.size() << "\n";
    for (const auto& pair : livestocks) {
        if (pair.second == nullptr) continue;
        const std::string& key = pair.first;
        const std::size_t comma = key.find(',');
        const int x = std::stoi(key.substr(0, comma));
        const int y = std::stoi(key.substr(comma + 1));
        out << x << " " << y << " ";
        pair.second->save(out);
    }
}

void Region::load(std::istream& in) {
    clearCrops();
    clearLivestocks();
    tiles = createDefaultTilesForRegion(defaultRegionIndexForName(name));
    pollutionLevel = 80;

    std::string marker;
    in >> marker;
    if (marker != "[REGION]") {
        name = marker;
        tiles = createDefaultTilesForRegion(defaultRegionIndexForName(name));
        applyNamedTiles(defaultRegionIndexForName(name));

        std::size_t oldCropCount = 0;
        in >> oldCropCount;
        for (std::size_t i = 0; i < oldCropCount; ++i) {
            Crop* crop = new Crop();
            crop->load(in);
            if (!in) {
                delete crop;
                break;
            }

            bool planted = false;
            if (!crop->isHarvested()) {
                for (int y = 0; y < Height && !planted; ++y) {
                    for (int x = 0; x < Width && !planted; ++x) {
                        if (canPlantAt(x, y)) {
                            crops[makePositionKey(x, y)] = crop;
                            planted = true;
                        }
                    }
                }
            }

            if (!planted) {
                delete crop;
            }
        }
        return;
    }

    in >> name >> pollutionLevel;

    int width = 0;
    int height = 0;
    in >> width >> height;

    std::vector<std::string> loadedTiles;
    loadedTiles.reserve(Height);
    for (int row = 0; row < height; ++row) {
        std::string line;
        in >> line;
        loadedTiles.push_back(line);
    }

    bool loadedValidTiles = false;
    if (width == Width && height == Height && loadedTiles.size() == static_cast<std::size_t>(Height)) {
        bool validRows = true;
        for (const std::string& row : loadedTiles) {
            if (row.size() != static_cast<std::size_t>(Width)) {
                validRows = false;
                break;
            }
        }

        if (validRows) {
            tiles = loadedTiles;
            loadedValidTiles = true;
        }
    }

    if (!loadedValidTiles) {
        tiles = createDefaultTilesForRegion(defaultRegionIndexForName(name));
    }
    applyNamedTiles(defaultRegionIndexForName(name));

    in >> marker;
    if (marker != "[CROPS]") return;

    std::size_t cropCount = 0;
    in >> cropCount;
    for (std::size_t i = 0; i < cropCount; ++i) {
        int x = 0;
        int y = 0;
        in >> x >> y;
        Crop* crop = new Crop();
        crop->load(in);
        if (in && isInside(x, y) && !hasCropAt(x, y) && !crop->isHarvested()) {
            crops[makePositionKey(x, y)] = crop;
        } else {
            delete crop;
            if (!in) break;
        }
    }

    in >> marker;
    if (marker != "[LIVESTOCKS]") return;

    std::size_t livestockCount = 0;
    in >> livestockCount;
    for (std::size_t i = 0; i < livestockCount; ++i) {
        int x = 0;
        int y = 0;
        in >> x >> y;
        Livestock* livestock = new Livestock();
        livestock->load(in);
        if (in && isInside(x, y) && !hasLivestockAt(x, y) && !livestock->isDead()) {
            livestocks[makePositionKey(x, y)] = livestock;
        } else {
            delete livestock;
            if (!in) break;
        }
    }
}

std::vector<std::string> Region::createDefaultTiles() {
    return createDefaultTilesForRegion(4);
}

std::vector<std::string> Region::createDefaultTilesForRegion(int regionIndex) {
    switch (regionIndex) {
    case 0:
        return {
            "CCCRRRCCCCRRRCCCC",
            "CCRRRCCCCCCRRRCCC",
            "CPPRCCPPCCCRRCCCC",
            "CPPCCCCPPCCCCRCCC",
            "CCCCRRCCCCPPCCCCC",
            "CCCRRCCCPPCCCCCCC",
            "CCPPCCCCRRRCCCCPC",
            "CCCCCPPPCRRCCCCCC",
            "CCRRCCCCCCCCPPCCC",
            "CRRRCCCPPPCCCCCCC",
            "CCCCCCFFRRCCCCPCC",
            "CCPCCCCFCCRRCCCCC",
            "CCCCCCCCFCCCCCCCC",
        };
    case 1:
        return {
            "CCCCCCCCCCCCCCCCC",
            "CCCCFFCCCCCCCCCCC",
            "CCCFFFCCCCCCCCCCC",
            "CCCCFFCCCCPPCCCCC",
            "CCCCCCCCCCPPCCCCC",
            "CCCFFCCCCCCCCCCCC",
            "CCCFFFCCCCCCCCFCC",
            "CCCCFFCCCCCCCCCCC",
            "CCCCCCCCPPCCCCCCC",
            "CCCCCCCCPPCCCCCCC",
            "CCCCCCCFFCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
        };
    case 2:
        return {
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCFFFCCCCCCCC",
            "CCCCCCCFFFCCCCCCC",
            "CCCCCCFFFCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCCCFCCCCCCCC",
            "CCCCCCCFFCCCCCCCC",
            "CCCCCCCCFCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
        };
    case 3:
        return {
            "CCCCPPPPPPPPCCCCC",
            "CCCPPPPPPPPPPPCCC",
            "CCPPPPCCFFPPPPCCC",
            "CPPPCCCCCCCPPPCCC",
            "CCPPCCRRRCCPPPPCC",
            "CCPPCCCCCCPPPPCCC",
            "CPPPPPCCCCPPPPPPC",
            "CCPPPFFCCCCCPPCCC",
            "CCCPPPPPCCCPPPCCC",
            "CCCCPPPPPPPPPCCCC",
            "CCCCCCPPPPCCCCCCC",
            "CCCCCCCCPPCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
        };
    case 4:
        return {
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCFFFCCCCCCCCFCC",
            "CCCFFFCCCCCCCCFCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCCFFFCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCCFFFCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCFFFCCCCCCCCFCC",
            "CCCCCCCCFFCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
        };
    case 5:
        return {
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCCCCCCCCFCCC",
            "CCCCCCCCCCCCFFCCC",
            "CCCCCCCCCCCCCFCCC",
            "CCCCPPCCCCCCCCCCC",
            "CCCCPPCCCCCCCCCCC",
            "CCCCCCCCCCCCCCCCF",
            "CCCCCCCCCCCFFCCCC",
            "CCCCCCCCCCFFFCCCC",
            "CCCCCCCCCCCCFCCCC",
            "CCRRCCCCCCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
        };
    case 6:
        return {
            "CCPPPPPPPPPPPPCCC",
            "CPPPPPPPPPPPPPPCC",
            "CPPPPRRPPPPPPPPCC",
            "CPPPPRRPPCCCCPPCC",
            "CCPPPPPPCCCCPPCCC",
            "CCPPCCFFCCCCPPCCC",
            "CPPPCCCCRRCCCCPPC",
            "CCPPCCFFRRCCCCCCC",
            "CCPPPPPPPPPPCCCCC",
            "CCCCPPPPPPPPPPCCC",
            "CCCCCCPPPPPPPCCCC",
            "CCCCCCCCPPPPCCCCC",
            "CCCCCCCCCCCCCCCCC",
        };
    case 7:
        return {
            "CCCCCCCCCCCCCCCCC",
            "CCCCFFCCCCCFFCCCC",
            "CCCCFFCCCCCFFCCCC",
            "CCCCFFCCCCCFFCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCCFFCCCCCFFCCCC",
            "CCCCFFCCCCCFFCCCC",
            "CCCCFFCCCCCFFCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCCFFCCCCCCCCCCC",
            "CCCCFFCCCCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
        };
    case 8:
        return {
            "CCCCCCRRCCCCCCCCC",
            "CCCCCRRRRRCCFFCCC",
            "CCCPPPCRRRCPPPCCC",
            "CCCPPPCCCCCPPPCCC",
            "CCCCCCRCCCRCCFFCC",
            "CCRRCCCCCCCCCRRCC",
            "CPPPCCCRRRCCCPPPC",
            "CCCCCCCCRCCCCCCCC",
            "CCCPPPCCCCCPPPCCC",
            "CCCCRRCCCCCRRCCCC",
            "CCCCCCPPPPPCCCCCC",
            "CCCCCCCCPCCCCCCCC",
            "CCCCCCCCCCCCCCCCC",
        };
    default:
        return createDefaultTilesForRegion(4);
    }
}

int Region::defaultRegionIndexForName(const std::string& name) {
    if (name == "North_West_Ruins" || name == "North_West_Wastes" || name == "North_West_Field") return 0;
    if (name == "North_Field") return 1;
    if (name == "North_East_Clean_Field" || name == "North_East_Ruins" || name == "North_East_Field") return 2;
    if (name == "West_Polluted_Field" || name == "West_Field") return 3;
    if (name == "Starting_Farm") return 4;
    if (name == "East_Clear_Field" || name == "East_Field") return 5;
    if (name == "South_West_Wasteland" || name == "South_West_Marsh" || name == "South_West_Field") return 6;
    if (name == "South_Farm_Field" || name == "South_Field") return 7;
    if (name == "South_East_Industrial" || name == "South_East_Basin" || name == "South_East_Field") return 8;
    return -1;
}

std::string Region::makePositionKey(int x, int y) const {
    return std::to_string(x) + "," + std::to_string(y);
}

void Region::applyNamedTiles(int regionIndex) {
    if (regionIndex >= 0) {
        const int gridX = regionIndex % WorldGridWidth;
        const int gridY = regionIndex / WorldGridWidth;

        if (gridY > 0) {
            setTile(8, 0, 'T');
        }
        if (gridX > 0) {
            setTile(0, 6, 'T');
        }
        if (gridY < WorldGridHeight - 1) {
            setTile(8, 12, 'T');
        }
        if (gridX < WorldGridWidth - 1) {
            setTile(16, 6, 'T');
        }
    }

    switch (regionIndex) {
    case 0:
        setTile(8, 6, 'B');
        break;
    case 2:
        setTile(8, 6, 'G');
        break;
    case 3:
        setTile(8, 6, 'G');
        break;
    case 4:
        setTile(5, 6, 'S');
        setTile(6, 6, 'K');
        setTile(8, 6, 'H');
        setTile(10, 6, 'G');
        setTile(11, 6, 'M');
        setTile(8, 8, 'B');
        break;
    case 5:
        setTile(8, 6, 'B');
        break;
    case 6:
        setTile(8, 6, 'B');
        break;
    case 8:
        setTile(8, 6, 'G');
        break;
    default:
        break;
    }
}

void Region::clearCrops() {
    for (auto& pair : crops) {
        delete pair.second;
    }
    crops.clear();
}

void Region::clearLivestocks() {
    for (auto& pair : livestocks) {
        delete pair.second;
    }
    livestocks.clear();
}

void Region::copyFrom(const Region& other) {
    name = other.name;
    tiles = other.tiles;
    pollutionLevel = other.pollutionLevel;
    crops.clear();
    livestocks.clear();

    for (const auto& pair : other.crops) {
        if (pair.second != nullptr) {
            crops[pair.first] = new Crop(*pair.second);
        }
    }

    for (const auto& pair : other.livestocks) {
        if (pair.second != nullptr) {
            livestocks[pair.first] = new Livestock(*pair.second);
        }
    }
}
