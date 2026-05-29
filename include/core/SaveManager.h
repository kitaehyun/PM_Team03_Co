#pragma once

#include <string>

class GameState;
class Region;

class SaveManager {
public:
    bool saveGame(const GameState& state, const std::string& filename) const;
    bool loadGame(GameState& state, const std::string& filename) const;
    bool saveGame(const GameState& state, const Region& farmRegion, const std::string& filename) const;
    bool loadGame(GameState& state, Region& farmRegion, const std::string& filename) const;
};
