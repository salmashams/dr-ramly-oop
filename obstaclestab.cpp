#include "obstaclestab.h"
#include "ui_obstaclestab.h"
#include <QMessageBox>

ObstaclesTab::ObstaclesTab(QWidget *parent)
    : QWidget(parent), ui(new Ui::ObstaclesTab), currentPlayer(0), gameOver(false)
{
    ui->setupUi(this);

    cells.resize(6);
    for (int r = 0; r < 6; ++r) {
        cells[r].resize(6);
        for (int c = 0; c < 6; ++c) {
            QPushButton* btn = new QPushButton("", this);
            btn->setMinimumSize(50, 50);
            btn->setFont(QFont("Arial", 14, QFont::Bold));
            btn->setProperty("row", r);
            btn->setProperty("col", c);
            connect(btn, &QPushButton::clicked, this, &ObstaclesTab::onCellClicked);
            ui->gridLayout->addWidget(btn, r, c);
            cells[r][c] = btn;
        }
    }

    connect(ui->btnRestart, &QPushButton::clicked, this, &ObstaclesTab::onRestartClicked);
    setupGame();
}

ObstaclesTab::~ObstaclesTab()
{
    delete ui;
}

void ObstaclesTab::setupGame()
{
    board = std::make_unique<obstacles_ttt::ObstacleBoard>();
    players[0] = std::make_shared<bgf::Player<char>>("Player 1 (X)", 'X', bgf::PlayerType::HUMAN);
    players[1] = std::make_shared<bgf::Player<char>>("Player 2 (O)", 'O', bgf::PlayerType::HUMAN);
    players[0]->set_board_ptr(board.get());
    players[1]->set_board_ptr(board.get());

    currentPlayer = 0;
    gameOver = false;
    ui->lblStatus->setText("Turn: Player 1 (X)");
    updateBoardUI();
}

void ObstaclesTab::updateBoardUI()
{
    const auto& matrix = board->get_board_matrix();
    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 6; ++c) {
            char ch = matrix[r][c];
            if (ch == '#') {
                cells[r][c]->setText("#");
                cells[r][c]->setEnabled(false);
                cells[r][c]->setStyleSheet("background-color: #555; color: white;");
            } else {
                cells[r][c]->setText(ch == 0 || ch == ' ' ? "" : QString(ch));
                cells[r][c]->setEnabled(true);
                cells[r][c]->setStyleSheet("");
            }
        }
    }
}

void ObstaclesTab::onCellClicked()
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

void ObstaclesTab::onRestartClicked()
{
    setupGame();
}
