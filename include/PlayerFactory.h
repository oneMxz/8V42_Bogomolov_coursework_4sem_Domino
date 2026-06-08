#pragma once
#include <memory>
#include <string>
#include "Player.h"
#include "Export.h"
#include "ComputerPlayer.h"   // для Difficulty
#include "HumanPlayer.h"  

enum class PlayerType { Human, Computer };

class DOMINO_API PlayerFactory {
public:
    static DOMINO_API std::unique_ptr<Player> createPlayer(PlayerType type, const std::string& name, Difficulty diff = Difficulty::Medium);
};