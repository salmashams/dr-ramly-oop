#ifndef XOTAB_H
#define XOTAB_H

#include <QWidget>
#include <memory>
#include "XO_Game.h"

QT_BEGIN_NAMESPACE
namespace Ui { class XOTab; }
QT_END_NAMESPACE

class XOTab : public QWidget
{
    Q_OBJECT

public:
    explicit XOTab(QWidget *parent = nullptr);
    ~XOTab();

private slots:
    void onCellClicked(int row, int col);
    void onResetClicked();
    void onModeChanged(int idx);

private:
    Ui::XOTab *ui;
    std::shared_ptr<XOBoard> board;
    std::shared_ptr<bgf::Player<char>> players[2];
    int currentTurn = 0;
    bool gameOver = false;
    bool vsAI = false;

    void setupUi();
    void newGame(bool ai);
    void updateUI();
    void checkGameState();
};

#endif // XOTAB_H
