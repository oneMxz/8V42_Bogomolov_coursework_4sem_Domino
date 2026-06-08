#pragma once
#include <vector>
#include <memory>
#include "Player.h"
#include "Export.h"

class DOMINO_API ScoreManager {
private:
    int _targetScore;
public:
    ScoreManager(int target = 100);
    void setTarget(int target);
    int getTarget() const;
    int calculateRoundWinner(const std::vector<std::unique_ptr<Player>>& players) const;
    bool isGameOver(const std::vector<std::unique_ptr<Player>>& players);
};