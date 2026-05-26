#include "world/ResidenceRegion.h"

ResidenceRegion::ResidenceRegion() : Region("Residence") {
    tiles = createResidenceTiles();
}

std::vector<std::string> ResidenceRegion::createResidenceTiles() {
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
