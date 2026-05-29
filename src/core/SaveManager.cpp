#include "core/SaveManager.h"

#include "core/GameState.h"
#include "world/Region.h"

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

    state.load(in);
    if (!(static_cast<bool>(in) || in.eof())) {
        return false;
    }

    return true;
}

bool SaveManager::saveGame(const GameState& state, const Region& farmRegion, const std::string& filename) const {
    std::ofstream out(filename);
    if (!out) {
        return false;
    }

    state.save(out, &farmRegion);
    return static_cast<bool>(out);
}

bool SaveManager::loadGame(GameState& state, Region& farmRegion, const std::string& filename) const {
    std::ifstream in(filename);
    if (!in) {
        return false;
    }

    state.load(in, &farmRegion);
    if (!(static_cast<bool>(in) || in.eof())) {
        return false;
    }

    return true;
}
