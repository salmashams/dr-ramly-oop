#include "miseretab.h"
#include "ui_miseretab.h"
#include <QMessageBox>

MisereTab::MisereTab(QWidget *parent)
    : QWidget(parent), ui(new Ui::MisereTab), currentPlayer(0), gameOver(false)
{
    ui->setupUi(this);

    cells.resize(3);
    for (int r = 0; r < 3; ++r) {
        cells[r].resize(3);
        for (int c = 0; c < 3; ++c) {
            QPushButton* btn = new QPushButton("", this);
            btn->setMinimumSize(80, 80);
            btn->setFont(QFont("Arial", 20, QFont::Bold));
            btn->setProperty("row", r);
            btn->setProperty("col", c);
            connect(btn, &QPushButton::clicked, this, &MisereTab::onCellClicked);
            ui->gridLayout->addWidget(btn, r, c);
            cells[r][c] = btn;
        }
    }

    connect(ui->btnRestart, &QPushButton::clicked, this, &MisereTab::onRestartClicked);
    setupGame();
}

MisereTab::~MisereTab()
{
    delete ui;
}

void MisereTab::setupGame()
{
    board = std::make_unique<MisereBoard>();
    players[0] = std::make_shared<bgf::Player<char>>("Player 1 (X)", 'X', bgf::PlayerType::HUMAN);
    players[1] = std::make_shared<bgf::Player<char>>("Player 2 (O)", 'O', bgf::PlayerType::HUMAN);
    players[0]->set_board_ptr(board.get());
    players[1]->set_board_ptr(board.get());

    currentPlayer = 0;
    gameOver = false;
    ui->lblStatus->setText("Turn: Player 1 (X) - Avoid 3 in a row!");
    updateBoardUI();
}

void MisereTab::updateBoardUI()
{
    const auto& matrix = board->get_board_matrix();
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            char ch = matrix[r][c];
            cells[r][c]->setText(ch == 0 || ch == ' ' ? "" : QString(ch));
        }
    }
}

void MisereTab::onCellClicked()
{
    if (gameOver) return;
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    int r = btn->property("row").toInt();
    int c = btn->property("col").toInt();
    char sym = players[currentPlayer]->get_symbol();

    bgf::Move<char> move(r, c, sym);
    if (board->update_board(move)) {
        updateBoardUI();
        if (board->is_lose(*players[currentPlayer])) {
            gameOver = true;
            QString loser = QString::fromStdString(players[currentPlayer]->get_name());
            QString winner = QString::fromStdString(players[1 - currentPlayer]->get_name());
            ui->lblStatus->setText(winner + " Wins! (" + loser + " made 3 in a row)");
            QMessageBox::information(this, "Game Over", winner + " Wins!");
        } else if (board->is_win(*players[currentPlayer])) {
            gameOver = true;
            QString winner = QString::fromStdString(players[currentPlayer]->get_name());
            ui->lblStatus->setText(winner + " Wins!");
            QMessageBox::information(this, "Game Over", winner + " Wins!");
        } else if (board->is_draw(*players[currentPlayer])) {
            gameOver = true;
            ui->lblStatus->setText("Draw!");
            QMessageBox::information(this, "Game Over", "It's a Draw!");
        } else {
            currentPlayer = 1 - currentPlayer;
            ui->lblStatus->setText("Turn: " + QString::fromStdString(players[currentPlayer]->get_name()));
        }
    }
}

void MisereTab::onRestartClicked()
{
    setupGame();
}
