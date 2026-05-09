#include "SaveManager.h"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

SaveManager::SaveManager(const std::string& path)
    : savePath(path) {}

bool SaveManager::load(GameData& data) const {
    std::ifstream file(savePath);

    if (!file.is_open()) {
        return false;
    }

    std::string line;

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string key;
        std::string value;

        if (std::getline(iss, key, '=') && std::getline(iss, value)) {
            try {
                int intValue = std::stoi(value);

                if (key == "day") {
                    data.day = intValue;
                } else if (key == "level") {
                    data.level = intValue;
                } else if (key == "gold") {
                    data.gold = intValue;
                } else if (key == "exp") {
                    data.exp = intValue;
                }
            } catch (const std::invalid_argument&) {
                return false;
            } catch (const std::out_of_range&) {
                return false;
            }
        }
    }

    return true;
}

bool SaveManager::save(const GameData& data) const {
    std::filesystem::path path(savePath);

    if (path.has_parent_path()) {
        std::filesystem::create_directories(path.parent_path());
    }

    std::ofstream file(savePath);

    if (!file.is_open()) {
        return false;
    }

    file << "day=" << data.day << '\n';
    file << "level=" << data.level << '\n';
    file << "gold=" << data.gold << '\n';
    file << "exp=" << data.exp << '\n';

    return true;
}
