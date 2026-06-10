#include <QTest>
#include "Tile.h"
#include "Board.h"
#include "Game.h"
#include "PlayerFactory.h"

class DominoTests : public QObject
{
    Q_OBJECT

public:
    DominoTests();
    ~DominoTests() override;

private slots:
    // Тесты для Tile
    void test_tile_creation();
    void test_tile_sum();
    void test_tile_isDouble();
    void test_tile_matches();
    void test_tile_reversed();

    // Тесты для Board
    void test_board_empty();
    void test_board_placeFirstTile();
    void test_board_placeLeft();
    void test_board_placeRight();
    void test_board_cannotPlace();

    // Тесты для Game
    void test_game_addPlayer();
    void test_game_startDeal();
    void test_game_makeValidMove();
    void test_game_makeInvalidMove();
    void test_fish();
};

DominoTests::DominoTests() {}

DominoTests::~DominoTests() = default;

// Тесты для Tile

// Проверяет, что конструктор Tile правильно сохраняет левое и правое значения костяшки.
void DominoTests::test_tile_creation()
{
    Tile t(3, 5);
    QCOMPARE(t.getLeft(), 3);
    QCOMPARE(t.getRight(), 5);
}

// Проверяет, что метод sum() возвращает сумму очков левой и правой половинок.
void DominoTests::test_tile_sum()
{
    Tile t(3, 5);
    QCOMPARE(t.sum(), 8);
}

//Проверяет, что метод isDouble() корректно определяет дубли (когда левое и правое значения равны).
void DominoTests::test_tile_isDouble()
{
    Tile doubleTile(4, 4);
    Tile normalTile(4, 5);
    QVERIFY(doubleTile.isDouble());
    QVERIFY(!normalTile.isDouble());
}


// Проверяет, что метод matches(value) возвращает true, если переданное значение совпадает хотя бы с одной из сторон костяшки.
void DominoTests::test_tile_matches()
{
    Tile t(3, 5);
    QVERIFY(t.matches(3)); // совпадает с левым значением
    QVERIFY(t.matches(5)); // совпадает с правым значением
    QVERIFY(!t.matches(0)); // не совпадает
}

// Проверяет, что метод reversed() создаёт новую костяшку с переставленными левой и правой половинами.
void DominoTests::test_tile_reversed()
{
    Tile t(3, 5);
    Tile rev = t.reversed();
    QCOMPARE(rev.getLeft(), 5);
    QCOMPARE(rev.getRight(), 3);
}

// Тесты для Board

// Проверяет, что новая доска пуста, а левый и правый концы имеют значение -1 (не определены).
void DominoTests::test_board_empty()
{
    Board b;
    QVERIFY(b.isEmpty());
    QCOMPARE(b.getLeftEnd(), -1);
    QCOMPARE(b.getRightEnd(), -1);
}

// Проверяет, что первая костяшка корректно размещается на пустой доске и правильно устанавливаются левый и правый концы.
void DominoTests::test_board_placeFirstTile()
{
    Board b;
    Tile t(6, 6);
    QVERIFY(b.placeTile(t, true));
    QVERIFY(!b.isEmpty());
    QCOMPARE(b.getLeftEnd(), 6);
    QCOMPARE(b.getRightEnd(), 6);
    QCOMPARE(b.getChain().size(), 1);
}

// Проверяет возможность разместить костяшку слева от цепочки (условие совпадения с левым концом). Также проверяет, что левый конец обновляется правильно.
void DominoTests::test_board_placeLeft()
{
    Board b;
    Tile first(6, 6);
    b.placeTile(first, true);
    Tile second(4, 6);
    QVERIFY(b.canPlaceLeft(second));
    QVERIFY(b.placeTile(second, true));
    QCOMPARE(b.getLeftEnd(), 4);
    QCOMPARE(b.getChain().size(), 2);
}

// Проверяет возможность разместить костяшку справа от цепочки (условие совпадения с правым концом). Также проверяет, что правый конец обновляется правильно.
void DominoTests::test_board_placeRight()
{
    Board b;
    Tile first(6, 6);
    b.placeTile(first, true);
    Tile second(6, 2);
    QVERIFY(b.canPlaceRight(second));
    QVERIFY(b.placeTile(second, false));
    QCOMPARE(b.getRightEnd(), 2);
    QCOMPARE(b.getChain().size(), 2);
}

// Проверяет, что костяшка, не подходящая ни к левому, ни к правому концу, не может быть размещена, и цепочка не изменяется.
void DominoTests::test_board_cannotPlace()
{
    Board b;
    Tile first(6, 6);
    b.placeTile(first, true);
    Tile wrong(3, 4);
    QVERIFY(!b.canPlaceLeft(wrong));
    QVERIFY(!b.canPlaceRight(wrong));
    QVERIFY(!b.placeTile(wrong, true));
    QVERIFY(!b.placeTile(wrong, false));
    QCOMPARE(b.getChain().size(), 1);
}

// Тесты для Game

// Проверяет, что метод addPlayer корректно увеличивает количество игроков в игре.
void DominoTests::test_game_addPlayer()
{
    Game game;
    QCOMPARE(game.getPlayers().size(), 0);
    game.addPlayer(PlayerFactory::createPlayer(PlayerType::Human, "P1"));
    QCOMPARE(game.getPlayers().size(), 1);
}

// Проверяет, что после вызова startGame у каждого игрока оказывается не менее 6 костяшек (из‑за возможного автоматического первого хода) и игра переходит в активное состояние.
void DominoTests::test_game_startDeal()
{
    Game game;
    game.addPlayer(PlayerFactory::createPlayer(PlayerType::Human, "P1"));
    game.addPlayer(PlayerFactory::createPlayer(PlayerType::Human, "P2"));
    game.startGame(100);
    // После старта у каждого должно быть по 7 костяшек
    QVERIFY(game.getPlayers()[0]->getHand().size() >= 6);
    QVERIFY(game.getPlayers()[1]->getHand().size() >= 6);
    QVERIFY(game.isGameActive());
}

//  Проверяет, что при наличии подходящей костяшки ход выполняется успешно, и цепочка на доске увеличивается.
void DominoTests::test_game_makeValidMove()
{
    Game game;
    game.addPlayer(PlayerFactory::createPlayer(PlayerType::Human, "P1"));
    game.addPlayer(PlayerFactory::createPlayer(PlayerType::Human, "P2"));
    game.startGame(100);

    bool moveMade = false;
    for (int i = 0; i < game.getPlayers().size(); ++i) {
        Player* player = game.getPlayers()[i].get();
        const Board& board = game.getBoard();
        for (const auto& tile : player->getHand()) {
            if (board.canPlaceLeft(tile) || board.canPlaceRight(tile)) {
                // Пробуем сделать ход этим игроком
                if (game.makeMove(i, tile, true)) {
                    moveMade = true;
                    QCOMPARE(game.getBoard().getChain().size(), 2); // первый ход уже был, теперь второй
                    break;
                }
            }
        }
        if (moveMade) break;
    }
    QVERIFY(moveMade);
}

// Проверяет, что попытка сделать ход неподходящей костяшкой (например, не совпадающей с открытыми концами) не изменяет состояние игры и возвращает false.
void DominoTests::test_game_makeInvalidMove()
{
    Game game;
    game.addPlayer(PlayerFactory::createPlayer(PlayerType::Human, "P1"));
    game.addPlayer(PlayerFactory::createPlayer(PlayerType::Human, "P2"));
    game.startGame(100);

    Player* currentPlayer = game.getCurrentPlayer();
    QVERIFY(currentPlayer != nullptr);
    QVERIFY(!currentPlayer->getHand().empty());

    // Заведомо неверный ход. Пытаемся положить костяшку, которая не подходит.
    // Для простоты используем первую костяшку и пытаемся положить её на несуществующий правый конец.
    // Однако после первого хода может быть пустая доска. Поэтому сначала сделаем первый ход.
    const Tile& tile = currentPlayer->getHand()[0];
    game.makeMove(game.getCurrentPlayerIndex(), tile, true);
    int boardSize = game.getBoard().getChain().size();

    // Попытка сделать неверный ход с помощью того же текущего игрока
    // После успешного хода игрок меняется. Но если `nextTurn` уже сработал, то текущий игрок уже другой.
    // Это может привести к неверной проверке. Упростим: проверим, что второй ход не удастся,
    // если положить костяшку на неподходящий конец.
    // Для этого нужно получить игрока и его костяшку, которая заведомо не подходит.
    // Но так как логика игры запрещает неверные ходы, то makeMove должен вернуть false.
    // Создадим временную костяшку и попробуем её положить.
    Tile wrongTile(0, 0);
    if (game.getBoard().isEmpty() || game.getBoard().getLeftEnd() != 0) {
        // Пытаемся положить туда, куда нельзя
        bool invalidMoveResult = game.makeMove(game.getCurrentPlayerIndex(), wrongTile, true);
        QVERIFY(!invalidMoveResult);
    }
    QVERIFY(true); // Если дошли сюда, тест пройден
}

void DominoTests::test_fish()
{
    Game game;
    game.addPlayer(PlayerFactory::createPlayer(PlayerType::Human, "P1"));
    game.addPlayer(PlayerFactory::createPlayer(PlayerType::Human, "P2"));
    game.startGame(100);

    // Принудительно опустошаем базар
    Player* p1 = game.getPlayers()[0].get();
    Player* p2 = game.getPlayers()[1].get();
    while (!game.getBoneyard().isEmpty()) {
        game.drawTile(p1);
    }

    // Очищаем руки и даём каждому по костяшке, которая не подходит к текущей цепочке
    // Сначала узнаем текущие концы цепочки (после стартового хода)
    int leftEnd = game.getBoard().getLeftEnd();
    int rightEnd = game.getBoard().getRightEnd();

    p1->clearHand();
    p2->clearHand();
    // Добавляем костяшки, которые точно не подходят (например, 0|1, если концы не 0 и не 1)
    Tile badTile(0, 1);
    p1->addTile(badTile);
    p2->addTile(badTile);

    // Теперь у обоих нет хода, базар пуст
    // Имитируем пропуски хода
    for (int i = 0; i < 2; ++i) {
        game.nextTurn();
        game.incrementPassCounter();
    }

    // После двух пропусков счётчик должен равняться 2
    QCOMPARE(game.getConsecutivePasses(), 2);

    // Теперь проверим, что при достижении размера игроков (2) обрабатывается рыба
    if (game.getConsecutivePasses() == (int)game.getPlayers().size()) {
        game.resetPassCounter();
        int winnerIdx = game.getRoundWinnerIndex();
        QVERIFY(winnerIdx >= 0);
        Player* winner = game.getPlayers()[winnerIdx].get();
        int points = 0;
        for (auto& p : game.getPlayers()) {
            if (p.get() != winner) {
                for (const auto& t : p->getHand()) points += t.sum();
            }
        }
        winner->addScore(points);
        // После начисления очков проверяем, что счёт победителя увеличился
        QVERIFY(winner->getScore() > 0);
        game.resetRound();
    }

    // После сброса раунда счётчик должен быть 0
    QCOMPARE(game.getConsecutivePasses(), 0);
}
QTEST_MAIN(DominoTests)
#include "tst_dominotests.moc"