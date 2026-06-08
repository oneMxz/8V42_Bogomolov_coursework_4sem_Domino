#pragma once
#include <string>
#include <vector>
#include "Tile.h"
#include "Player.h"
#include "Export.h"

class DOMINO_API History {
private:
    std::vector<std::string> _records;
public:
    void addMove(const Player& player, const Tile& tile, bool onLeft);
    void addEvent(const std::string& event);
    bool saveToFile(const std::string& filename) const;
    const std::vector<std::string>& getRecords() const { return _records; }
};