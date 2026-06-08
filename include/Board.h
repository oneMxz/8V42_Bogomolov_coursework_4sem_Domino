#pragma once
#include <vector>
#include "Tile.h"
#include "Export.h"

class DOMINO_API Board {
private:
    std::vector<Tile> _chain;
    int _leftEnd;
    int _rightEnd;
public:
    Board();
    bool placeTile(const Tile& tile, bool onLeft);
    int getLeftEnd() const;
    int getRightEnd() const;
    bool canPlaceLeft(const Tile& tile) const;
    bool canPlaceRight(const Tile& tile) const;
    bool canPlace(const Tile& tile) const;
    bool isEmpty() const;
    const std::vector<Tile>& getChain() const;
};