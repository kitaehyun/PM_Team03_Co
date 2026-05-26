# Team Collaboration Report

## Member Contributions

- Initial game structure: built the base CMake project, console game loop, `GameState`, save/load flow, and basic class structure.
- Building system: implemented residence, storage, barn, farm upgrades, building effects, and building interior regions.
- Crop/livestock system: implemented crop growth, watering, harvesting, crop grades, livestock production, collection, and pollution damage.
- Shop/market/map/inventory system: implemented slot inventory, item database, shop, marketplace, item prices, and region map variations.
- Pollution system: designed pollution value/stage logic and soil, air, water, and global pollution concepts.
- Integration: merged all console systems, converted SFML pollution logic into pure console C++, fixed build issues, and organized the final submission structure.

## Top 3 Important Commits

1. `86be1df Merge crop and livestock systems into console integration`
   - Integrated crop and livestock mechanics with the existing console game flow.
   - Resolved conflicts in `Game`, `GameState`, `Region`, `Player`, and `Livestock`.

2. `0c7e5ee Merge shop market map and inventory systems`
   - Integrated slot-based inventory, shop, marketplace, and region map updates.
   - Updated CMake and scripts so the merged console version builds and runs.

3. `1d4b48f Add console pollution system integration`
   - Ported pollution logic from the SFML branch into pure C++.
   - Connected global pollution to region state and added console pollution status output.

## Git Graph Summary

The final integration work was organized into two branches:

```text
integration/console-no-pollution
├── Merge building system into console integration
├── Merge crop and livestock systems into console integration
└── Merge shop market map and inventory systems

integration/console-with-pollution
└── Add console pollution system integration
```

The first branch provides a stable console version without pollution. The second branch starts from that stable branch and adds the console-converted pollution system without SFML dependencies.
