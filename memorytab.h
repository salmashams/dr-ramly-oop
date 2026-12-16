#ifndef MEMORYTAB_H
#define MEMORYTAB_H

#include <QWidget>
#include <memory>
#include <array>
#include "Memory_Game.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MemoryTab; }
QT_END_NAMESPACE

class MemoryTab : public QWidget
{
    Q_OBJECT

public:
    explicit MemoryTab(QWidget *parent = nullptr);
    ~MemoryTab();

private slots:
    void onCellClicked(int row, int col);
    void onResetClicked();
    void onModeChanged(int idx);

private:
    Ui::MemoryTab *ui;

    std::unique_ptr<MemoryBoard> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    int  turn = 0;
    bool gameOver = false;
    bool vsAI = false;
    QString winnerMsg;

    void setupUi();
    void newGame(bool ai);
    void updateUI();
};

#endif // MEMORYTAB_H
