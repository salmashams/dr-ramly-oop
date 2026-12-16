#ifndef DIAMONDTAB_H
#define DIAMONDTAB_H

#include <QWidget>
#include <QPushButton>
#include <QVector>
#include <memory>
#include "Diamond_Game.h"

namespace Ui {
class DiamondTab;
}

class DiamondTab : public QWidget
{
    Q_OBJECT

public:
    explicit DiamondTab(QWidget *parent = nullptr);
    ~DiamondTab();

private slots:
    void onCellClicked();
    void onRestartClicked();

private:
    Ui::DiamondTab *ui;
    std::unique_ptr<DiamondBoard> board;
    std::shared_ptr<bgf::Player<char>> players[2];
    int currentPlayer;
    bool gameOver;
    QVector<QVector<QPushButton*>> cells;

    bool isValidDiamondCell(int r, int c);
    void setupGame();
    void updateBoardUI();
};

#endif // DIAMONDTAB_H
