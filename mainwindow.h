#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <memory>
#include <QPushButton>
#include <QLabel>
#include <QTextEdit>
#include <QScrollArea >
#include "ui_mainwindow.h"
#include "BoardWidget.h"
#include "HandWidget.h"
#include "Game.h"
#include "ILogger.h"
#include <QStackedWidget>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onNewGameClicked();
    void onExitClicked();
    void onDrawFromBoneyard();
    void onSaveHistory();
    void onExitToMenu();
    void onTileChosen(int index);

private:

private:
    int _lastPlayerIndex = -1;
    void switchToGameMode(int numPlayers, bool vsComputer, int targetScore);
    void updateGameUI();
    void computerMove();

    Ui::MainWindow *ui;

    std::unique_ptr<Game> _game;
    std::unique_ptr<ILogger> _logger;
    BoardWidget* _boardWidget = nullptr;
    HandWidget* _handWidget = nullptr;
    QLabel* _currentPlayerLabel = nullptr;
    QLabel* _scoreLabel = nullptr;
    QTextEdit* _historyEdit = nullptr;

    QStackedWidget* _stackedWidget;
    QWidget* _menuWidget;
    QWidget* _gameWidget = nullptr;
    QLabel* _boneyardLabel;

    QVBoxLayout* _scoresLayout;
    QList<QLabel*> _scoreLabels;
    QScrollArea* _handScrollArea;
    QScrollArea* _boardScrollArea;
};

#endif