#pragma once
#include <string>
#include <vector>
#include "Tile.h"
#include "Export.h"

class DOMINO_API Player {
protected:
    std::string _name;
    std::vector<Tile> _hand;
    int _score;
public:
    Player(const std::string& name);
    virtual ~Player() = default;
    virtual Tile chooseTile(const std::vector<int>& availableEnds) = 0;
    void addTile(const Tile& tile);
    void removeTile(const Tile& tile);
    const std::vector<Tile>& getHand() const;
    int getScore() const;
    void addScore(int points);
    bool canPlay(const std::vector<int>& ends) const;
    std::string getName() const;
    void clearHand();
};