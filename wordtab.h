#ifndef WORDTAB_H
#define WORDTAB_H

#include <QWidget>
#include <memory>
#include <array>
#include "Word.h"

QT_BEGIN_NAMESPACE
namespace Ui { class WordTab; }
QT_END_NAMESPACE

class WordTab : public QWidget
{
    Q_OBJECT

public:
    explicit WordTab(QWidget *parent = nullptr);
    ~WordTab();

private slots:
    void onCellClicked(int row, int col);
    void onResetClicked();
    void onModeChanged(int idx);

private:
    Ui::WordTab *ui;

    std::unique_ptr<WordBoard> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    int  turn = 0;
    bool gameOver = false;
    bool vsAI = false;
    QString winnerMsg;

    void setupUi();
    void newGame(bool ai);
    void updateUI();
    char cell(int r, int c) const;
};

#endif // WORDTAB_H
