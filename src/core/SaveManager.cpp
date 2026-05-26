#include "core/SaveManager.h"

#include "core/GameState.h"

#include <fstream>

bool SaveManager::saveGame(const GameState& state, const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) {
        return false;
    }

    state.save(out);
    return static_cast<bool>(out);
}

bool SaveManager::loadGame(GameState& state, const std::string& filename) const {
    std::ifstream in(filename);
    if (!in) {
        return false;
    }

    GameState loadedState;
    loadedState.load(in);
    if (!(static_cast<bool>(in) || in.eof())) {
        return false;
    }

    state = loadedState;
    return true;
}
