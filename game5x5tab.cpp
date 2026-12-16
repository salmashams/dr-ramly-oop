#include "game5x5tab.h"
#include "ui_game5x5tab.h"

#include <QColor>
#include <QFont>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

Game5x5Tab::Game5x5Tab(QWidget *parent)
    : QWidget(parent), ui(new Ui::Game5x5Tab)
{
    ui->setupUi(this);
    setupUi();
    newGame(false);
    updateUI();
}

Game5x5Tab::~Game5x5Tab() { delete ui; }

void Game5x5Tab::setupUi()
{
    ui->grid->setRowCount(5);
    ui->grid->setColumnCount(5);
    ui->grid->horizontalHeader()->setVisible(false);
    ui->grid->verticalHeader()->setVisible(false);
    ui->grid->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->grid->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->grid->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->grid->setSelectionMode(QAbstractItemView::NoSelection);

    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            ui->grid->setItem(r, c, new QTableWidgetItem(""));

    connect(ui->grid, &QTableWidget::cellClicked, this, &Game5x5Tab::onCellClicked);

    ui->mode->clear();
    ui->mode->addItems({"Human vs Human", "Human vs AI"});
    connect(ui->mode, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &Game5x5Tab::onModeChanged);

    connect(ui->btnReset, &QPushButton::clicked,
            this, &Game5x5Tab::onResetClicked);
}

void Game5x5Tab::newGame(bool ai)
{
    vsAI = ai;
    turn = 0;
    gameOver = false;

    board.reset();
    board = std::make_unique<Board5x5>();

    players[0] = std::make_shared<bgf::Player<char>>(
        "Player 1", 'X', bgf::PlayerType::HUMAN);

    if (vsAI)
        players[1] = std::make_shared<Board5x5MinimaxPlayer>("AI", 'O');
    else
        players[1] = std::make_shared<bgf::Player<char>>(
            "Player 2", 'O', bgf::PlayerType::HUMAN);

    for (auto& p : players)
        if (p) p->set_board_ptr(board.get());
}

char Game5x5Tab::cell(int r, int c) const
{
    return board->get_board_matrix()[r][c];
}

void Game5x5Tab::updateUI()
{
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            QTableWidgetItem* it = ui->grid->item(r, c);
            if (!it) { it = new QTableWidgetItem(); ui->grid->setItem(r, c, it); }

            char ch = cell(r, c);
            it->setText(ch == ' ' ? QString() : QString(QChar(ch)));
            it->setTextAlignment(Qt::AlignCenter);

            QFont f = it->font();
            f.setPointSize(22);
            f.setBold(true);
            it->setFont(f);

            if (ch == 'X')      it->setForeground(QColor("#89b4fa"));
            else if (ch == 'O') it->setForeground(QColor("#f38ba8"));
            else                it->setForeground(QColor("#cdd6f4"));
        }
    }

    int scoreX = board->countLines('X');
    int scoreO = board->countLines('O');
    ui->scoreX->setText(QString("X: %1").arg(scoreX));
    ui->scoreO->setText(QString("O: %1").arg(scoreO));

    if (gameOver) {
        QString res = (scoreX > scoreO) ? "X wins!" : (scoreO > scoreX) ? "O wins!" : "Draw!";
        ui->turn->setText("Game over — " + res);
        ui->grid->setEnabled(false);
    } else {
        ui->grid->setEnabled(true);
        ui->turn->setText(QString("Turn: %1 (%2) | Moves: %3/24")
            .arg(QString::fromStdString(players[turn]->get_name()))
            .arg(QChar(players[turn]->get_symbol()))
            .arg(board->get_n_moves()));
    }
}

void Game5x5Tab::onCellClicked(int row, int col)
{
    if (gameOver) return;

    char sym = players[turn]->get_symbol();
    bgf::Move<char> m(row, col, sym);
    if (!board->update_board(m)) return;

    if (board->get_n_moves() >= 24) gameOver = true;
    else turn = 1 - turn;

    if (!gameOver && vsAI &&
        players[turn]->get_type() == bgf::PlayerType::AI) {
        auto mv = players[turn]->choose_move();
        if (mv) board->update_board(*mv);
        if (board->get_n_moves() >= 24) gameOver = true;
        else turn = 1 - turn;
    }

    updateUI();

    if (gameOver) {
        int scoreX = board->countLines('X');
        int scoreO = board->countLines('O');
        QString res = (scoreX > scoreO) ? "X wins!" : (scoreO > scoreX) ? "O wins!" : "Draw!";
        QMessageBox::information(this, "5x5 Tic-Tac-Toe", res);
    }
}

void Game5x5Tab::onResetClicked()
{
    newGame(ui->mode->currentIndex() == 1);
    updateUI();
}

void Game5x5Tab::onModeChanged(int idx)
{
    newGame(idx == 1);
    updateUI();
}
