#pragma once
#include <vector>
#include "Tile.h"
#include "Export.h"

class DOMINO_API Boneyard {
private:
    std::vector<Tile> _tiles;
public:
    Boneyard();
    void shuffle();
    bool isEmpty() const;
    Tile draw();
    size_t size() const;
};