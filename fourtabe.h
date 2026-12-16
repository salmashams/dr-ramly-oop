#ifndef FOURTABE_H
#define FOURTABE_H

#include <QWidget>
#include <memory>
#include <array>
#include "FourInARow.h"

QT_BEGIN_NAMESPACE
namespace Ui { class FourTabe; }
QT_END_NAMESPACE

class FourTabe : public QWidget
{
    Q_OBJECT

public:
    explicit FourTabe(QWidget *parent = nullptr);
    ~FourTabe();

private slots:
    void onCellClicked(int row, int col);
    void onResetClicked();
    void onModeChanged(int idx);

private:
    Ui::FourTabe *ui;

    std::unique_ptr<four_in_a_row::FourBoard> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    int  turn = 0;
    bool gameOver = false;
    bool vsAI = false;

    void setupUi();
    void newGame(bool ai);
    void updateUI();
    char cell(int r, int c) const;
};

#endif // FOURTABE_H