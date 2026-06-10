#include "mainwindow.h"
#include "gamesettingsdialog.h"
#include "PlayerFactory.h"
#include "LoggerFactory.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QScrollArea>
#include <QTimer>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Создаём стек и делаем его центральным виджетом
    _stackedWidget = new QStackedWidget(this);
    setCentralWidget(_stackedWidget);

    // --- Главное меню (создаём в коде) ---
    _menuWidget = new QWidget;
    QVBoxLayout* menuLayout = new QVBoxLayout(_menuWidget);
    menuLayout->setAlignment(Qt::AlignCenter);
    menuLayout->setContentsMargins(0, 50, 0, 0); // отступ сверху

    menuLayout->addStretch();

    QLabel* title = new QLabel("ДОМИНО");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 28pt; font-weight: bold;");
    menuLayout->addWidget(title);
    menuLayout->addSpacing(40);

    QPushButton* newGameBtn = new QPushButton("Новая игра");
    QPushButton* exitBtn = new QPushButton("Выход");
    newGameBtn->setMinimumSize(200, 50);
    exitBtn->setMinimumSize(200, 50);

    menuLayout->addWidget(newGameBtn);
    menuLayout->addWidget(exitBtn);
    menuLayout->addStretch();

    connect(newGameBtn, &QPushButton::clicked, this, &MainWindow::onNewGameClicked);
    connect(exitBtn, &QPushButton::clicked, this, &MainWindow::onExitClicked);

    // --- Игровой виджет (пока пустой) ---
    _gameWidget = new QWidget;

    _stackedWidget->addWidget(_menuWidget);
    _stackedWidget->addWidget(_gameWidget);
    _stackedWidget->setCurrentWidget(_menuWidget);

    statusBar()->showMessage("Статус: Готов к игре");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::switchToGameMode(int numPlayers, bool vsComputer, int targetScore)
{
    _lastPlayerIndex = -1;

    // Удаляем старый игровой виджет, если он существует
    if (_gameWidget) {
        _stackedWidget->removeWidget(_gameWidget);
        delete _gameWidget;
        _gameWidget = nullptr;
    }
    // Создаём новый игровой виджет
    _gameWidget = new QWidget;
    _stackedWidget->addWidget(_gameWidget);
    // Очищаем предыдущее содержимое игрового виджета
    QLayout* oldLayout = _gameWidget->layout();
    if (oldLayout) delete oldLayout;

    QHBoxLayout* mainLayout = new QHBoxLayout(_gameWidget);

    // --- Левая колонка (счёт, целевой счёт, кнопки) ---
    QVBoxLayout* leftColumn = new QVBoxLayout;
    leftColumn->setAlignment(Qt::AlignTop);

    QLabel* scoresTitle = new QLabel("Счёт игры");
    scoresTitle->setStyleSheet("font-weight: bold; font-size: 14px;");
    leftColumn->addWidget(scoresTitle);

    // Информация о текущем игроке
    _currentPlayerLabel = new QLabel("Текущий игрок: ");
    _scoreLabel = new QLabel("Счёт: 0");
    leftColumn->addWidget(_currentPlayerLabel);
    leftColumn->addWidget(_scoreLabel);

    _scoresLayout = new QVBoxLayout;
    leftColumn->addLayout(_scoresLayout);

    QLabel* targetLabel = new QLabel(QString("Целевая сумма: %1").arg(targetScore));
    leftColumn->addWidget(targetLabel);

    leftColumn->addStretch();

    // Кнопки управления
    QVBoxLayout* buttonLayout = new QVBoxLayout;
    QPushButton* drawBtn = new QPushButton("Взять из базара");
    QPushButton* saveBtn = new QPushButton("Сохранить историю");
    QPushButton* menuBtn = new QPushButton("Выйти в меню");
    buttonLayout->addWidget(drawBtn);
    buttonLayout->addWidget(saveBtn);
    buttonLayout->addWidget(menuBtn);
    leftColumn->addLayout(buttonLayout);

    // --- Правая колонка (игровое поле, рука) ---
    QVBoxLayout* rightColumn = new QVBoxLayout;

    // История ходов
    _historyEdit = new QTextEdit;
    _historyEdit->setReadOnly(true);
    _historyEdit->setMaximumHeight(150);
    rightColumn->addWidget(_historyEdit);

    // Игровое поле
    _boardWidget = new BoardWidget;
    _boardScrollArea = new QScrollArea;
    _boardScrollArea->setWidget(_boardWidget);
    _boardScrollArea->setWidgetResizable(false);   // важно: false, чтобы виджет сам задавал размер
    _boardScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    _boardScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    _boardScrollArea->setMinimumHeight(120);
    _boardScrollArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    rightColumn->addWidget(_boardScrollArea);
    _boardWidget->setStyleSheet("background-color: lightgray;");

    // Рука игрока с прокруткой
    _handWidget = new HandWidget;
    _handScrollArea = new QScrollArea;
    _handScrollArea->setWidget(_handWidget);
    _handScrollArea->setWidgetResizable(false);
    _handScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    _handScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    _handScrollArea->setMinimumHeight(120);
    _handWidget->setMinimumHeight(100);
    _handScrollArea->setMinimumHeight(120);
    _handScrollArea->setMaximumHeight(150);
    rightColumn->addWidget(_handScrollArea);
    _handWidget->setStyleSheet("background-color: lightyellow;");

    // Базар
    _boneyardLabel = new QLabel("Осталось в базаре: 0");
    rightColumn->addWidget(_boneyardLabel);

    mainLayout->addLayout(leftColumn, 1);
    mainLayout->addLayout(rightColumn, 3);

    // --- Подключение сигналов ---
    connect(drawBtn, &QPushButton::clicked, this, &MainWindow::onDrawFromBoneyard);
    connect(saveBtn, &QPushButton::clicked, this, &MainWindow::onSaveHistory);
    connect(menuBtn, &QPushButton::clicked, this, &MainWindow::onExitToMenu);
    connect(_handWidget, &HandWidget::tileChosen, this, &MainWindow::onTileChosen);

    // --- Инициализация логики ---
    _logger = LoggerFactory::createLogger(LoggerType::Console);
    _game = std::make_unique<Game>(std::move(_logger));

    if (vsComputer) {
        _game->addPlayer(PlayerFactory::createPlayer(PlayerType::Human, "Игрок"));
        _game->addPlayer(PlayerFactory::createPlayer(PlayerType::Computer, "Компьютер", Difficulty::Medium));
    } else {
        for (int i = 1; i <= numPlayers; ++i) {
            _game->addPlayer(PlayerFactory::createPlayer(PlayerType::Human, "Игрок " + std::to_string(i)));
        }
    }
    _game->startGame(targetScore);
    qDebug() << "numPlayers:" << numPlayers << "vsComputer:" << vsComputer;

    updateGameUI();
    _stackedWidget->setCurrentWidget(_gameWidget);
}

void MainWindow::updateGameUI()
{
    if (!_game) return;

    const Board& board = _game->getBoard();
    _boardWidget->setBoard(board.getChain());
    _boardWidget->updateGeometry();
    _boardWidget->adjustSize();
    _boardScrollArea->widget()->adjustSize();
    _boardScrollArea->viewport()->update();

    Player* current = _game->getCurrentPlayer();
    _currentPlayerLabel->setText(QString("Текущий игрок: %1").arg(current->getName().c_str()));
    _scoreLabel->setText(QString("Счёт: %1").arg(current->getScore()));

    if (dynamic_cast<HumanPlayer*>(current)) {
        int currentIndex = _game->getCurrentPlayerIndex();
        if (_lastPlayerIndex != currentIndex && _lastPlayerIndex != -1) {
            _handWidget->clear();
            _handWidget->setEnabled(false);
            QMessageBox::information(this, "Передача хода", QString("Ход передан игроку %1.").arg(current->getName().c_str()));
            _handWidget->setEnabled(true);
        }
        _lastPlayerIndex = currentIndex;

        // Проверка наличия хода
        bool hasMove = false;
        const Board& board = _game->getBoard();
        for (const auto& tile : current->getHand()) {
            if (board.canPlaceLeft(tile) || board.canPlaceRight(tile)) {
                hasMove = true;
                break;
            }
        }

        // Отображение руки
        _handWidget->setSelectedIndex(-1);
        _handWidget->setHand(current->getHand());
        _handWidget->updateGeometry();
        _handWidget->adjustSize();
        _handScrollArea->widget()->adjustSize();
        _handScrollArea->update();
        _handWidget->setEnabled(true);

        if (!hasMove && _game->getBoneyard().isEmpty()) {
            _handWidget->setEnabled(false);
            QMessageBox msgBox;
            msgBox.setWindowTitle("Пропуск хода");
            msgBox.setText("У вас нет подходящей костяшки и базар пуст.\nНеобходимо пропустить ход.");
            msgBox.setStandardButtons(QMessageBox::Ok);
            msgBox.exec();
            _game->nextTurn();
            _game->incrementPassCounter();

            if (_game->getConsecutivePasses() == _game->getPlayers().size()) {
                // Рыба
                _game->resetPassCounter();
                int winnerIdx = _game->getRoundWinnerIndex();
                Player* winner = _game->getPlayers()[winnerIdx].get();
                int totalPoints = 0;
                for (const auto& p : _game->getPlayers()) {
                    if (p.get() != winner) {
                        for (const auto& t : p->getHand()) totalPoints += t.sum();
                    }
                }
                winner->addScore(totalPoints);
                _game->getHistory().addEvent("Рыба! Победитель: " + winner->getName() + ", получает " + std::to_string(totalPoints) + " очков");
                QMessageBox::information(this, "Рыба", QString("Рыба! Победитель раунда: %1\nНабрано очков: %2").arg(winner->getName().c_str()).arg(totalPoints));
                if (!_game->checkGameEnd()) {
                    _game->resetRound();
                    QTimer::singleShot(0, this, &MainWindow::updateGameUI);
                    return;
                } else {
                    QMessageBox::information(this, "Игра окончена", QString("Победитель игры: %1").arg(winner->getName().c_str()));
                    onExitToMenu();
                    return;
                }
            }
            QTimer::singleShot(0, this, &MainWindow::updateGameUI);
            return;
        }
    } else {
        // Компьютер
        _handWidget->clear();
        _handWidget->setEnabled(false);
        QTimer::singleShot(200, this, &MainWindow::computerMove);
    }

    // Обновление счёта всех игроков
    QLayoutItem* child;
    while ((child = _scoresLayout->takeAt(0)) != nullptr) {
        delete child->widget();
        delete child;
    }
    for (const auto& p : _game->getPlayers()) {
        QString text = QString("%1: %2 (%3 костяшек)")
                           .arg(p->getName().c_str())
                           .arg(p->getScore())
                           .arg(p->getHand().size());
        QLabel* label = new QLabel(text);
        _scoresLayout->addWidget(label);
    }

    if (_boneyardLabel) {
        _boneyardLabel->setText(QString("Осталось в базаре: %1").arg(_game->getBoneyard().size()));
    }

    // История ходов
    _historyEdit->clear();
    _historyEdit->append("=== Ход игры ===");
    for (const auto& record : _game->getHistory().getRecords()) {
        _historyEdit->append(record.c_str());
    }

    if (_game->checkRoundEnd() || _game->checkFish()) {
        int winnerIdx = _game->getRoundWinnerIndex();
        Player* winner = _game->getPlayers()[winnerIdx].get();
        QMessageBox::information(this, "Раунд окончен",
                                 QString("Победитель: %1\nНабрано очков: %2")
                                     .arg(winner->getName().c_str())
                                     .arg(winner->getScore()));
        if (!_game->checkGameEnd()) {
            _game->resetRound();
            updateGameUI();
        } else {
            QMessageBox::information(this, "Игра окончена",
                                     QString("Победитель игры: %1").arg(winner->getName().c_str()));
            onExitToMenu();
        }
    }
}

void MainWindow::computerMove()
{
    if (!_game) return;
    Player* current = _game->getCurrentPlayer();
    if (!dynamic_cast<ComputerPlayer*>(current)) return;

    const Board& board = _game->getBoard();
    std::vector<int> ends;
    if (!board.isEmpty()) {
        ends.push_back(board.getLeftEnd());
        ends.push_back(board.getRightEnd());
    }

    bool hasMove = false;
    for (const auto& tile : current->getHand()) {
        if (board.canPlaceLeft(tile) || board.canPlaceRight(tile)) {
            hasMove = true;
            break;
        }
    }
    if (!hasMove) {
        if (!_game->drawTile(current)) {
            qDebug() << "Computer has no move and boneyard empty, skip turn";
            _game->nextTurn();
            _game->incrementPassCounter();

            if (_game->getConsecutivePasses() == _game->getPlayers().size()) {
                // Рыба
                _game->resetPassCounter();
                int winnerIdx = _game->getRoundWinnerIndex();
                Player* winner = _game->getPlayers()[winnerIdx].get();
                int totalPoints = 0;
                for (const auto& p : _game->getPlayers()) {
                    if (p.get() != winner) {
                        for (const auto& t : p->getHand()) totalPoints += t.sum();
                    }
                }
                winner->addScore(totalPoints);
                _game->getHistory().addEvent("Рыба! Победитель: " + winner->getName() + ", получает " + std::to_string(totalPoints) + " очков");
                QMessageBox::information(this, "Рыба", QString("Рыба! Победитель раунда: %1\nНабрано очков: %2").arg(winner->getName().c_str()).arg(totalPoints));
                if (!_game->checkGameEnd()) {
                    _game->resetRound();
                    updateGameUI();
                    return;
                } else {
                    QMessageBox::information(this, "Игра окончена", QString("Победитель игры: %1").arg(winner->getName().c_str()));
                    onExitToMenu();
                    return;
                }
            }
            updateGameUI();
            return;
        } else {
            qDebug() << "Computer drew a tile, now trying to play";
            QTimer::singleShot(50, this, &MainWindow::computerMove);
            updateGameUI();
            return;
        }
    }

    Tile chosen = current->chooseTile(ends);
    bool onLeft = board.canPlaceLeft(chosen);
    bool onRight = board.canPlaceRight(chosen);
    if (!onLeft && !onRight) {
        _game->nextTurn();
    } else {
        if (onLeft)
            _game->makeMove(_game->getCurrentPlayerIndex(), chosen, true);
        else
            _game->makeMove(_game->getCurrentPlayerIndex(), chosen, false);
    }
    updateGameUI();
}

void MainWindow::onNewGameClicked()
{
    GameSettingsDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        int numPlayers = dlg.getNumberOfPlayers();
        bool vsComputer = dlg.isVsComputer();
        int targetScore = dlg.getTargetScore();
        qDebug() << "Players:" << dlg.getNumberOfPlayers() << "vsComputer:" << dlg.isVsComputer();


        switchToGameMode(numPlayers, vsComputer, targetScore);
    }
}

void MainWindow::onExitClicked()
{
    QApplication::quit();
}

void MainWindow::onExitToMenu()
{
    _game.reset();
    if (_gameWidget) {
        _stackedWidget->removeWidget(_gameWidget);
        delete _gameWidget;
        _gameWidget = nullptr;
    }
    _stackedWidget->setCurrentWidget(_menuWidget);
    statusBar()->showMessage("Статус: Готов к игре");
}

void MainWindow::onDrawFromBoneyard()
{
    if (!_game) return;
    Player* current = _game->getCurrentPlayer();
    if (!current || !dynamic_cast<HumanPlayer*>(current)) return;

    // Проверяем, есть ли уже ход
    const Board& board = _game->getBoard();
    bool hasMove = false;
    for (const auto& tile : current->getHand()) {
        if (board.canPlaceLeft(tile) || board.canPlaceRight(tile)) {
            hasMove = true;
            break;
        }
    }
    if (hasMove) {
        QMessageBox::information(this, "Информация", "У вас уже есть возможный ход. Выберите костяшку.");
        return;
    }

    if (_game->getBoneyard().isEmpty()) {
        QMessageBox::information(this, "Базар", "Базар пуст. Ход будет пропущен.");
        _game->nextTurn();
        updateGameUI();
        return;
    }

    if (_game->drawTile(current)) {
        updateGameUI();
    } else {
        QMessageBox::information(this, "Базар", "Не удалось взять костяшку.");
    }
}

void MainWindow::onSaveHistory()
{
    if (!_game) return;
    QString fileName = QFileDialog::getSaveFileName(this, "Сохранить историю", "", "*.txt");
    if (!fileName.isEmpty()) {
        _game->getHistory().saveToFile(fileName.toStdString());
    }
}

void MainWindow::onTileChosen(int index)
{
    _handWidget->setSelectedIndex(index);
    if (!_game) return;
    Player* current = _game->getCurrentPlayer();
    if (!current || !dynamic_cast<HumanPlayer*>(current)) return;

    const Tile& tile = current->getHand()[index];
    const Board& board = _game->getBoard();

    bool canLeft = board.canPlaceLeft(tile);
    bool canRight = board.canPlaceRight(tile);
    if (!canLeft && !canRight) {
        QMessageBox::information(this, "Невозможно", "Эта костяшка не подходит.");
        return;
    }

    bool onLeft = false;
    if (canLeft && !canRight) onLeft = true;
    else if (!canLeft && canRight) onLeft = false;
    else {
        QMessageBox msgBox;
        msgBox.setWindowTitle("Куда положить?");
        msgBox.setText("Выберите сторону:");
        QPushButton* leftBtn = msgBox.addButton("Слева", QMessageBox::YesRole);
        QPushButton* rightBtn = msgBox.addButton("Справа", QMessageBox::NoRole);
        msgBox.exec();
        onLeft = (msgBox.clickedButton() == leftBtn);
    }

    qDebug() << "Human chooses tile:" << tile.getLeft() << tile.getRight() << "onLeft" << onLeft;
    bool success = _game->makeMove(_game->getCurrentPlayerIndex(), tile, onLeft);
    if (success) {
        updateGameUI();
    } else {
        QMessageBox::warning(this, "Ошибка", "Ход не удался.");
    }
    _handWidget->setSelectedIndex(-1);
}