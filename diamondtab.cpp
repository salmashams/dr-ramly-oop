#include "diamondtab.h"
#include "ui_diamondtab.h"
#include <QMessageBox>
#include <cmath>

DiamondTab::DiamondTab(QWidget *parent)
    : QWidget(parent), ui(new Ui::DiamondTab), currentPlayer(0), gameOver(false)
{
    ui->setupUi(this);

    cells.resize(5);
    for (int r = 0; r < 5; ++r) {
        cells[r].resize(5);
        for (int c = 0; c < 5; ++c) {
            if (isValidDiamondCell(r, c)) {
                QPushButton* btn = new QPushButton("", this);
                btn->setMinimumSize(60, 60);
                btn->setFont(QFont("Arial", 16, QFont::Bold));
                btn->setProperty("row", r);
                btn->setProperty("col", c);
                connect(btn, &QPushButton::clicked, this, &DiamondTab::onCellClicked);
                ui->gridLayout->addWidget(btn, r, c);
                cells[r][c] = btn;
            } else {
                cells[r][c] = nullptr;
            }
        }
    }

    connect(ui->btnRestart, &QPushButton::clicked, this, &DiamondTab::onRestartClicked);
    setupGame();
}

DiamondTab::~DiamondTab()
{
    delete ui;
}

bool DiamondTab::isValidDiamondCell(int r, int c)
{
    return std::abs(r - 2) + std::abs(c - 2) <= 2;
}

void DiamondTab::setupGame()
{
    board = std::make_unique<DiamondBoard>();
    players[0] = std::make_shared<bgf::Player<char>>("Player 1 (X)", 'X', bgf::PlayerType::HUMAN);
    players[1] = std::make_shared<bgf::Player<char>>("Player 2 (O)", 'O', bgf::PlayerType::HUMAN);
    players[0]->set_board_ptr(board.get());
    players[1]->set_board_ptr(board.get());

    currentPlayer = 0;
    gameOver = false;
    ui->lblStatus->setText("Turn: Player 1 (X)");
    updateBoardUI();
}

void DiamondTab::updateBoardUI()
{
    const auto& matrix = board->get_board_matrix();
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (cells[r][c]) {
                char ch = matrix[r][c];
                cells[r][c]->setText(ch == 0 || ch == ' ' ? "" : QString(ch));
            }
        }
    }
}

void DiamondTab::onCellClicked()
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
        if (board->is_win(*players[currentPlayer])) {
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

void DiamondTab::onRestartClicked()
{
    setupGame();
}
