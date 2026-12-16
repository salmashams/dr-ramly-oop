#ifndef FOURBYFOURTAB_H
#define FOURBYFOURTAB_H

#include <QWidget>
#include <memory>
#include "TicTacToe4x4.h"

QT_BEGIN_NAMESPACE
namespace Ui { class FourByFourTab; }
QT_END_NAMESPACE

class FourByFourTab : public QWidget
{
    Q_OBJECT

public:
    explicit FourByFourTab(QWidget *parent = nullptr);
    ~FourByFourTab();

private slots:
    void onCellClicked(int row, int col);
    void onResetClicked();
    void onModeChanged(int idx);

private:
    Ui::FourByFourTab *ui;
    std::shared_ptr<ttt_4x4::Board4x4> board;
    std::shared_ptr<bgf::Player<char>> players[2];
    int currentTurn = 0;
    bool gameOver = false;
    bool vsAI = false;

    int selectedRow = -1;
    int selectedCol = -1;

    void setupUi();
    void newGame(bool ai);
    void updateUI();
    void checkGameState();
};

#endif // FOURBYFOURTAB_H