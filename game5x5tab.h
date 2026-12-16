#ifndef GAME5X5TAB_H
#define GAME5X5TAB_H

#include <QWidget>
#include <memory>
#include <array>
#include "Game5x5.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Game5x5Tab; }
QT_END_NAMESPACE

class Game5x5Tab : public QWidget
{
    Q_OBJECT

public:
    explicit Game5x5Tab(QWidget *parent = nullptr);
    ~Game5x5Tab();

private slots:
    void onCellClicked(int row, int col);
    void onResetClicked();
    void onModeChanged(int idx);

private:
    Ui::Game5x5Tab *ui;

    std::unique_ptr<Board5x5> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    int  turn = 0;
    bool gameOver = false;
    bool vsAI = false;

    void setupUi();
    void newGame(bool ai);
    void updateUI();
    char cell(int r, int c) const;
};

#endif // GAME5X5TAB_H
