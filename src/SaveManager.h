#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H

#include <string>

struct GameData {
    int day = 1;
    int level = 1;
    int gold = 100;
    int exp = 0;
};

class SaveManager {
private:
    std::string savePath;

public:
    explicit SaveManager(const std::string& path);

    bool load(GameData& data) const;
    bool save(const GameData& data) const;
};

#endif
