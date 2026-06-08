#include "gamesettingsdialog.h"
#include <QButtonGroup>
#include <QMessageBox>

GameSettingsDialog::GameSettingsDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUi(this);
    setupConnections();
    onPlayerTypeChanged(); // начальное состояние
}

GameSettingsDialog::~GameSettingsDialog() {}

void GameSettingsDialog::setupConnections()
{
    connect(okButton, &QPushButton::clicked, this, &GameSettingsDialog::onOkClicked);
    connect(cancelButton, &QPushButton::clicked, this, &GameSettingsDialog::onCancelClicked);
    connect(radioVsComputer, &QRadioButton::toggled, this, &GameSettingsDialog::onPlayerTypeChanged);
    connect(radio2Players, &QRadioButton::toggled, this, &GameSettingsDialog::onPlayerTypeChanged);
    connect(radio3Players, &QRadioButton::toggled, this, &GameSettingsDialog::onPlayerTypeChanged);
    connect(radio4Players, &QRadioButton::toggled, this, &GameSettingsDialog::onPlayerTypeChanged);
}

void GameSettingsDialog::onPlayerTypeChanged()
{
    bool vsComputer = radioVsComputer->isChecked();
}
void GameSettingsDialog::onOkClicked()
{
    accept();
}

void GameSettingsDialog::onCancelClicked()
{
    reject();
}

int GameSettingsDialog::getNumberOfPlayers() const
{
    if (radio2Players->isChecked()) return 2;
    if (radio3Players->isChecked()) return 3;
    if (radio4Players->isChecked()) return 4;
    if (radioVsComputer->isChecked()) return 1; // 1 человек + компьютер
    return 2; // default
}

bool GameSettingsDialog::isVsComputer() const
{
    return radioVsComputer->isChecked();
}

int GameSettingsDialog::getTargetScore() const
{
    return targetSpinBox->value();
}