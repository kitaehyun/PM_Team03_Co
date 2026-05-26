# Apocalypse Farm Rebirth

Apocalypse Farm Rebirth is a console-based C++ farming, survival, and management simulation game. The player survives in a polluted world by managing crops, livestock, buildings, inventory, shops, markets, maps, and pollution recovery.

## Core Features

- 3x3 world map with region movement and building entrances
- Crop planting, watering, growth, pollution damage, grading, harvesting, and seed conversion
- Livestock pens, livestock purchase, daily production, collection, and pollution damage
- Player inventory with slot and stack management
- Shop and marketplace systems for buying and selling items
- Building upgrade system for residence, storage, barn, and farm
- Console pollution system for air, water, soil zones, region pollution, and purification
- Save/load support through plain text save files

## How to Build

From the project root:

```bash
bash scripts/build.sh
```

This runs CMake and creates the executable:

```text
build/main
```

## How to Run

The required run script starts Docker first and launches the game inside the container:

```bash
bash scripts/run.sh
```

If the Docker image does not exist, `scripts/run.sh` automatically runs:

```bash
bash docker/docker_build.sh
```

You can also build the Docker image manually:

```bash
bash docker/docker_build.sh
```

## Controls

- `w/a/s/d`: move
- `p`: purify polluted tile
- `t`: till soil
- `1-9`: plant crop type
- `r`: water crop
- `h`: harvest crop
- `b`: build livestock pen
- `c`: collect livestock product
- `e`: interact with shop or marketplace tile
- `x`: open crop/livestock shop
- `v`: sell item
- `u`: building upgrade shop
- `z`: show pollution status
- `i`: inventory
- `m`: status
- `n`: next day
- `f`: save
- `l`: load
- `q`: quit

## Project Structure

```text
.
├── assets/
├── build/
├── docker/
│   ├── Dockerfile
│   └── docker_build.sh
├── docs/
│   ├── code-report.md
│   └── team-collaboration.md
├── scripts/
│   ├── build.sh
│   └── run.sh
├── src/
├── .gitignore
├── CMakeLists.txt
└── README.md
```
