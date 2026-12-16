#ifndef MISERETAB_H
#define MISERETAB_H

#include <QWidget>
#include <QPushButton>
#include <QVector>
#include <memory>
#include "Misere_Game.h"

namespace Ui {
class MisereTab;
}

class MisereTab : public QWidget
{
    Q_OBJECT

public:
    explicit MisereTab(QWidget *parent = nullptr);
    ~MisereTab();

private slots:
    void onCellClicked();
    void onRestartClicked();

private:
    Ui::MisereTab *ui;
    std::unique_ptr<MisereBoard> board;
    std::shared_ptr<bgf::Player<char>> players[2];
    int currentPlayer;
    bool gameOver;
    QVector<QVector<QPushButton*>> cells;

    void setupGame();
    void updateBoardUI();
};

#endif // MISERETAB_H
