#pragma once

#include "world/Region.h"

class ResidenceRegion : public Region {
public:
    ResidenceRegion();
    
private:
    std::vector<std::string> createResidenceTiles();
};
