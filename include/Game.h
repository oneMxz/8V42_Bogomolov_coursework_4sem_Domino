#pragma once
#include <vector>
#include <memory>
#include "Player.h"
#include "Board.h"
#include "Boneyard.h"
#include "ScoreManager.h"
#include "History.h"
#include "ILogger.h"
#include "Export.h"

class DOMINO_API Game {
private:
    std::vector<std::unique_ptr<Player>> _players;
    Board _board;
    Boneyard _boneyard;
    ScoreManager _scoreManager;
    History _history;
    int _currentPlayerIndex;
    bool _gameActive;
    std::unique_ptr<ILogger> _logger;

    int _consecutivePasses = 0;
public:
    Game(std::unique_ptr<ILogger> logger = nullptr);
    void addPlayer(std::unique_ptr<Player> player);
    void startGame(int targetScore);
    bool makeMove(int playerIndex, const Tile& tile, bool onLeft);
    void nextTurn();
    bool checkRoundEnd();
    bool checkGameEnd();
    Player* getCurrentPlayer();
    int getCurrentPlayerIndex() const;
    const Board& getBoard() const;
    const std::vector<std::unique_ptr<Player>>& getPlayers() const;
    History& getHistory();
    bool isGameActive() const;
    bool drawTile(Player* player);               // взять костяшку из базара
    bool checkFish();                            // проверить рыбу
    void resetRound();                           // начать новый раунд
    const Boneyard& getBoneyard() const;   
    int getRoundWinnerIndex() const;

    void incrementPassCounter();
    void resetPassCounter();
    int getConsecutivePasses() const;
};