#ifndef PYRAMIDTAB_H
#define PYRAMIDTAB_H

#include <QWidget>
#include <memory>
#include "Pyramid_Game.h"

QT_BEGIN_NAMESPACE
namespace Ui { class PyramidTab; }
QT_END_NAMESPACE

class PyramidTab : public QWidget
{
    Q_OBJECT

public:
    explicit PyramidTab(QWidget *parent = nullptr);
    ~PyramidTab();

private slots:
    void onCellClicked(int row, int col);
    void onResetClicked();
    void onModeChanged(int idx);

private:
    Ui::PyramidTab *ui;
    std::shared_ptr<pyramid_ttt::PyramidBoard> board;
    std::shared_ptr<bgf::Player<char>> players[2];
    int currentTurn = 0;
    bool gameOver = false;
    bool vsAI = false;

    void setupUi();
    void newGame(bool ai);
    void updateUI();
    void checkGameState();
};

#endif // PYRAMIDTAB_H
