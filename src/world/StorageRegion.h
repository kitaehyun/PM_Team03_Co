#pragma once

#include "world/Region.h"

class StorageRegion : public Region {
public:
    StorageRegion();
    
private:
    std::vector<std::string> createStorageTiles();
};
