#ifndef NUMERICALTAB_H
#define NUMERICALTAB_H

#include <QWidget>
#include <memory>
#include <array>
#include "numerical.h"

QT_BEGIN_NAMESPACE
namespace Ui { class NumericalTab; }
QT_END_NAMESPACE

class NumericalTab : public QWidget
{
    Q_OBJECT

public:
    explicit NumericalTab(QWidget *parent = nullptr);
    ~NumericalTab();

private slots:
    void onCellClicked(int row, int col);
    void onResetClicked();
    void onModeChanged(int idx);

private:
    Ui::NumericalTab *ui;

    std::unique_ptr<numerical_ttt::NumericalBoard> board;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> players;
    int  turn = 0;
    bool gameOver = false;
    bool vsAI = false;

    void setupUi();
    void newGame(bool ai);
    void updateUI();
    void refreshNumberPicker();
    int  cell(int r, int c) const;
    int  currentNumber() const;
};

#endif // NUMERICALTAB_H
