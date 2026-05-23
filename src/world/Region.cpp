#include "world/Region.h"

#include "item/ItemDatabase.h"
#include "player/Player.h"

#include <istream>
#include <ostream>
#include <string>

namespace {
constexpr int PurifyCost = 25;
constexpr int PotatoHarvestExp = 2;
constexpr int PurifyExp = 10;
constexpr int TillExp = 2;

std::string getCropProductId(const std::string& cropName) {
    if (cropName == "Potato") {
        return "potato";
    }
    if (cropName == "Carrot") {
        return "carrot";
    }

    return "";
}

Item makeHarvestItemForCrop(const Crop& crop) {
    const ItemDatabase itemDatabase;
    const ItemData* itemData = itemDatabase.findItem(getCropProductId(crop.getName()));
    if (itemData != nullptr) {
        return Item(itemData->id, itemData->name, 1, itemData->baseSellPrice, itemData->maxStack);
    }

    return Item(crop.getName(), 1, crop.getBasePrice());
}
}

Region::Region() : name("Unnamed_Region"), tiles(createDefaultTiles()) {
    applyNamedTiles();
}

Region::Region(const std::string& name) : name(name), tiles(createDefaultTiles()) {
    applyNamedTiles();
}

Region::~Region() {
    clearCrops();
}

Region::Region(const Region& other) {
    copyFrom(other);
}

Region& Region::operator=(const Region& other) {
    if (this != &other) {
        clearCrops();
        copyFrom(other);
    }

    return *this;
}

void Region::update() {
    for (auto& pair : crops) {
        if (pair.second != nullptr) {
            pair.second->update();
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

Crop* Region::getCropAt(int x, int y) {
    auto found = crops.find(makePositionKey(x, y));
    if (found == crops.end()) {
        return nullptr;
    }

    return found->second;
}

const Crop* Region::getCropAt(int x, int y) const {
    auto found = crops.find(makePositionKey(x, y));
    if (found == crops.end()) {
        return nullptr;
    }

    return found->second;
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
    if (!crop->isHarvestable()) {
        return false;
    }

    Item harvestedItem = makeHarvestItemForCrop(*crop);
    if (!player.getInventory().canAddItem(harvestedItem)) {
        return false;
    }

    crop->harvest();
    if (harvestedItem.getQuantity() > 0) {
        player.getInventory().addItem(harvestedItem);
        player.gainExp(PotatoHarvestExp);
    }

    delete crop;
    crops.erase(found);
    return true;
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

const std::map<std::string, Crop*>& Region::getCrops() const {
    return crops;
}

const std::string& Region::getName() const {
    return name;
}

void Region::save(std::ostream& out) const {
    // Region format:
    // [REGION]
    // name
    // width height
    // 17 rows of tile data
    // [CROPS]
    // cropCount
    // x y cropId cropName growthTime currentGrowth basePrice watered harvested
    out << "[REGION]\n";
    out << name << '\n';
    out << Width << ' ' << Height << '\n';
    for (const std::string& row : tiles) {
        out << row << '\n';
    }

    std::size_t savedCropCount = 0;
    for (const auto& pair : crops) {
        if (pair.second != nullptr) {
            ++savedCropCount;
        }
    }

    out << "[CROPS]\n";
    out << savedCropCount << '\n';
    for (const auto& pair : crops) {
        const Crop* crop = pair.second;
        if (crop == nullptr) {
            continue;
        }

        const std::string& key = pair.first;
        const std::size_t comma = key.find(',');
        const int x = std::stoi(key.substr(0, comma));
        const int y = std::stoi(key.substr(comma + 1));
        out << x << ' ' << y << ' ';
        crop->save(out);
    }
}

void Region::load(std::istream& in) {
    clearCrops();
    tiles = createDefaultTiles();

    std::string marker;
    in >> marker;
    if (marker != "[REGION]") {
        name = marker;
        applyNamedTiles();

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

    in >> name;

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
    if (width == Width && height == Height && loadedTiles.size() == Height) {
        bool validRows = true;
        for (const std::string& row : loadedTiles) {
            if (row.size() != Width) {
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
        tiles = createDefaultTiles();
        applyNamedTiles();
    }

    in >> marker;
    if (marker != "[CROPS]") {
        in.setstate(std::ios::failbit);
        return;
    }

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
            if (!in) {
                break;
            }
        }
    }
}

std::vector<std::string> Region::createDefaultTiles() {
    return {
        "CCCCCCCCCCCCCCCCC",
        "CCCCCCCCCCCCCCCCC",
        "CCFFFFCCPPPPPPPCC",
        "CCFFFFCCPPPWWPPCC",
        "CCCCCCCCPPPRRPPCC",
        "CCCCCCFFFPPPPPPCC",
        "CCCCPPFFFCCCCCCCC",
        "CCCCPPCCCCCCCCCCC",
        "CCCCCCCCCCCCCCCCC",
        "CCRRCCCCCCCCCWWCC",
        "CCCCCCCCCCCCCCCCC",
        "CCCCCCCCCCCCCCCCC",
        "CCCCCCCCCCCCCCCCC",
    };
}

std::string Region::makePositionKey(int x, int y) const {
    return std::to_string(x) + "," + std::to_string(y);
}

void Region::applyNamedTiles() {
    if (name != "Starting_Farm") {
        return;
    }

    setTile(8, 6, 'H');
    setTile(6, 6, 'S');
    setTile(10, 6, 'M');
}

void Region::clearCrops() {
    for (auto& pair : crops) {
        delete pair.second;
    }
    crops.clear();
}

void Region::copyFrom(const Region& other) {
    name = other.name;
    tiles = other.tiles;
    crops.clear();

    for (const auto& pair : other.crops) {
        if (pair.second != nullptr) {
            crops[pair.first] = new Crop(*pair.second);
        }
    }
}
