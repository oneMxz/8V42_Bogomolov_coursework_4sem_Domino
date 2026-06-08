#ifndef GAMESETTINGSDIALOG_H
#define GAMESETTINGSDIALOG_H

#include <QDialog>
#include "ui_gamesettingsdialog.h"

class GameSettingsDialog : public QDialog, public Ui::GameSettingsDialog
{
    Q_OBJECT

public:
    explicit GameSettingsDialog(QWidget *parent = nullptr);
    ~GameSettingsDialog();

    int getNumberOfPlayers() const;      // 2,3,4 или 1 (для режима "1+ПК")
    bool isVsComputer() const;           // true, если выбран режим с компьютером
    int getTargetScore() const;          // целевая сумма

private slots:
    void onOkClicked();
    void onCancelClicked();
    void onPlayerTypeChanged();

private:
    void setupConnections();
};

#endif