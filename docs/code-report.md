# Code Report

## Overall Module Structure

The project is a console-based C++ game organized under `src/`. `core` owns the game loop, state, time, and save/load flow. `world` owns regions, maps, building interiors, movement, crops, and livestock placement. `player` owns player stats and inventory access. `item`, `shop`, and `market` implement item definitions, purchasing, selling, and price lookup. `entity` contains the shared entity base class plus crop, livestock, and building systems. `pollution` contains pure C++ air, water, soil-zone, and global pollution logic.

## Required System Components

`Game` reads console commands and connects systems together. The player can move through regions, enter buildings, plant and harvest crops, buy livestock, use storage, sell items, upgrade buildings, and check pollution. `GameState` stores shared state: `Player`, `World`, `Marketplace`, `Shop`, `TimeManager`, `BuildingManager`, and `PollutionSystem`. `Region` stores tile maps, crops, livestock, and region pollution. Daily updates advance crops/livestock and update pollution.

The crop system supports crop types, growth time, watering, harvest grades, contaminated crops, seed conversion, and inventory rewards. The livestock system supports pens, purchase, production timers, collection, and death from high pollution. The building system supports residence, storage, barn, and farm upgrades. Shop and marketplace systems handle item buying, selling, and price display. The pollution system tracks air/water/soil pollution, computes a global value, affects region pollution, and can be purified from console commands.

## C++ Concepts Used

Classes are used throughout the project, including `Game`, `GameState`, `Player`, `World`, `Region`, `Crop`, `Livestock`, `Marketplace`, `Shop`, and `PollutionSystem`. Inheritance and virtual functions are used through the `Entity` base class, which is implemented by crops, livestock, and buildings. STL containers are used naturally: `std::vector` for maps, inventory slots, regions, and pollution zones; `std::map` for crop/livestock positions and market prices; and `std::string` for names and item IDs. Operator overloading is used in `Item` stream operators and comparison operators, and in `Pollution` arithmetic operators. Pointers and references are used for dynamic crops/livestock stored in regions and for passing shared game objects without unnecessary copying.

## AI Utilization

Generative AI was used to help integrate feature branches, resolve merge conflicts, convert the SFML-based pollution logic into console-only C++ logic, and reorganize the final project structure. AI-generated changes were checked by running CMake builds and smoke tests. Errors such as missing source files in CMake, duplicate command keys, stale include paths, and SFML-dependent types were identified through compiler output and corrected manually.
