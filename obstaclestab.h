#ifndef OBSTACLESTAB_H
#define OBSTACLESTAB_H

#include <QWidget>
#include <QPushButton>
#include <QVector>
#include <memory>
#include "ObstaclesTTT.h"

namespace Ui {
class ObstaclesTab;
}

class ObstaclesTab : public QWidget
{
    Q_OBJECT

public:
    explicit ObstaclesTab(QWidget *parent = nullptr);
    ~ObstaclesTab();

private slots:
    void onCellClicked();
    void onRestartClicked();

private:
    Ui::ObstaclesTab *ui;
    std::unique_ptr<obstacles_ttt::ObstacleBoard> board;
    std::shared_ptr<bgf::Player<char>> players[2];
    int currentPlayer;
    bool gameOver;
    QVector<QVector<QPushButton*>> cells;

    void setupGame();
    void updateBoardUI();
};

#endif // OBSTACLESTAB_H
