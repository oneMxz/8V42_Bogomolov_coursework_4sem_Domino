#pragma once
#include "Export.h"

class DOMINO_API Tile {
private:
    int _left;
    int _right;
public:
    Tile(int left, int right);
    int getLeft() const;
    int getRight() const;
    int sum() const;
    bool isDouble() const;
    bool matches(int value) const;
    Tile reversed() const;
};