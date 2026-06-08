#pragma once
#include "Player.h"
#include "Export.h"
#include <random>

enum class  Difficulty { Easy, Medium, Hard };

class DOMINO_API ComputerPlayer : public Player {
private:
    Difficulty _difficulty;
    static std::mt19937 _rng;
public:
    ComputerPlayer(const std::string& name, Difficulty diff = Difficulty::Medium);
    Tile chooseTile(const std::vector<int>& availableEnds) override;
};