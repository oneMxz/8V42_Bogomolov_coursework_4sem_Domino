#pragma once
#include "Player.h"
#include "Export.h"

class DOMINO_API HumanPlayer : public Player {
public:
    HumanPlayer(const std::string& name);
    Tile chooseTile(const std::vector<int>& availableEnds) override;
};