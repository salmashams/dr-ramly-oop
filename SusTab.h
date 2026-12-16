#ifndef SUSTAB_H
#define SUSTAB_H

#include <QWidget>
#include <memory>
#include <array>
#include "SUS.h"

QT_BEGIN_NAMESPACE
namespace Ui { class SusTab; }
QT_END_NAMESPACE

class SusTab : public QWidget
{
    Q_OBJECT

public:
    explicit SusTab(QWidget *parent = nullptr);
    ~SusTab();

private slots:
    void onCellClicked(int row, int col);
    void onResetClicked();
    void onModeChanged(int idx);

private:
    Ui::SusTab *ui;

    std::unique_ptr<sus::SUS_Board> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    int  turn = 0;
    bool gameOver = false;
    bool vsAI = false;

    void setupUi();
    void newGame(bool ai);
    void updateUI();
    char cell(int r, int c) const;
};

#endif // SUSTAB_H
