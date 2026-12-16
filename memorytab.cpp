#include "memorytab.h"
#include "ui_memorytab.h"

#include <QColor>
#include <QFont>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

MemoryTab::MemoryTab(QWidget *parent)
    : QWidget(parent), ui(new Ui::MemoryTab)
{
    ui->setupUi(this);
    setupUi();
    newGame(false);
    updateUI();
}

MemoryTab::~MemoryTab() { delete ui; }

void MemoryTab::setupUi()
{
    ui->grid->setRowCount(3);
    ui->grid->setColumnCount(3);
    ui->grid->horizontalHeader()->setVisible(false);
    ui->grid->verticalHeader()->setVisible(false);
    ui->grid->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->grid->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->grid->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->grid->setSelectionMode(QAbstractItemView::NoSelection);

    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            ui->grid->setItem(r, c, new QTableWidgetItem(""));

    connect(ui->grid, &QTableWidget::cellClicked, this, &MemoryTab::onCellClicked);

    ui->mode->clear();
    ui->mode->addItems({"Human vs Human", "Human vs AI"});
    connect(ui->mode, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MemoryTab::onModeChanged);

    connect(ui->btnReset, &QPushButton::clicked,
            this, &MemoryTab::onResetClicked);
}

void MemoryTab::newGame(bool ai)
{
    vsAI = ai;
    turn = 0;
    gameOver = false;
    winnerMsg.clear();

    board.reset();
    board = std::make_unique<MemoryBoard>();

    players[0] = std::make_shared<bgf::Player<char>>(
        "Player 1", 'X', bgf::PlayerType::HUMAN);

    if (vsAI)
        players[1] = std::make_shared<bgf::RandomPlayer<char>>("Computer", 'O');
    else
        players[1] = std::make_shared<bgf::Player<char>>(
            "Player 2", 'O', bgf::PlayerType::HUMAN);

    for (auto& p : players)
        if (p) p->set_board_ptr(board.get());
}

void MemoryTab::updateUI()
{
    auto matrix = gameOver ? board->get_board_matrix() : board->get_display_matrix();

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            QTableWidgetItem* it = ui->grid->item(r, c);
            if (!it) { it = new QTableWidgetItem(); ui->grid->setItem(r, c, it); }

            char ch = matrix[r][c];
            it->setText(ch == ' ' ? QString() : QString(QChar(ch)));
            it->setTextAlignment(Qt::AlignCenter);

            QFont f = it->font();
            f.setPointSize(28);
            f.setBold(true);
            it->setFont(f);

            if (ch == 'X')      it->setForeground(QColor("#89b4fa"));
            else if (ch == 'O') it->setForeground(QColor("#f38ba8"));
            else if (ch == '?') it->setForeground(QColor("#f9e2af"));
            else                it->setForeground(QColor("#cdd6f4"));
        }
    }

    if (gameOver) {
        ui->turn->setText("Game over — " + winnerMsg);
        ui->grid->setEnabled(false);
    } else {
        ui->grid->setEnabled(true);
        ui->turn->setText(QString("Turn: %1 (%2)")
            .arg(QString::fromStdString(players[turn]->get_name()))
            .arg(QChar(players[turn]->get_symbol())));
    }
}

void MemoryTab::onCellClicked(int row, int col)
{
    if (gameOver) return;

    char sym = players[turn]->get_symbol();
    bgf::Move<char> m(row, col, sym);
    if (!board->update_board(m)) return;

    if (board->is_win(*players[turn])) {
        gameOver = true;
        winnerMsg = QString("%1 (%2) wins!")
            .arg(QString::fromStdString(players[turn]->get_name()))
            .arg(QChar(sym));
    } else if (board->is_draw(*players[turn])) {
        gameOver = true;
        winnerMsg = "Draw!";
    } else {
        turn = 1 - turn;
    }

    if (!gameOver && vsAI &&
        players[turn]->get_type() != bgf::PlayerType::HUMAN) {
        auto mv = players[turn]->choose_move();
        if (mv) board->update_board(*mv);

        if (board->is_win(*players[turn])) {
            gameOver = true;
            winnerMsg = QString("%1 (%2) wins!")
                .arg(QString::fromStdString(players[turn]->get_name()))
                .arg(QChar(players[turn]->get_symbol()));
        } else if (board->is_draw(*players[turn])) {
            gameOver = true;
            winnerMsg = "Draw!";
        } else {
            turn = 1 - turn;
        }
    }

    updateUI();

    if (gameOver) {
        QMessageBox::information(this, "Memory Tic-Tac-Toe", winnerMsg);
    }
}

void MemoryTab::onResetClicked()
{
    newGame(ui->mode->currentIndex() == 1);
    updateUI();
}

void MemoryTab::onModeChanged(int idx)
{
    newGame(idx == 1);
    updateUI();
}
