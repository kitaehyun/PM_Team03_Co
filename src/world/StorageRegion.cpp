#include "world/StorageRegion.h"

StorageRegion::StorageRegion() : Region("Storage") {
    tiles = createStorageTiles();
}

std::vector<std::string> StorageRegion::createStorageTiles() {
    return {
        "WWWWWWWWWWWWWWWWW",
        "WCCCCCCCCCCCCCCEW",  // E = Exit portal
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WCCCCCCCCCCCCCCEW",
        "WWWWWWWWWWWWWWWWW",
    };
}
