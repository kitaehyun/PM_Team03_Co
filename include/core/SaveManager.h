#pragma once

#include <string>

class GameState;

class SaveManager {
public:
    bool saveGame(const GameState& state, const std::string& filename) const;
    bool loadGame(GameState& state, const std::string& filename) const;
};
