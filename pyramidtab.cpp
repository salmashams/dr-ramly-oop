#include "pyramidtab.h"
#include "ui_pyramidtab.h"
#include <QColor>
#include <QFont>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

PyramidTab::PyramidTab(QWidget *parent)
    : QWidget(parent), ui(new Ui::PyramidTab)
{
    ui->setupUi(this);
    setupUi();
    newGame(false);
    updateUI();
}

PyramidTab::~PyramidTab() { delete ui; }

void PyramidTab::setupUi()
{
    ui->grid->setRowCount(3);
    ui->grid->setColumnCount(5);
    ui->grid->horizontalHeader()->setVisible(false);
    ui->grid->verticalHeader()->setVisible(false);
    ui->grid->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->grid->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->grid->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->grid->setSelectionMode(QAbstractItemView::NoSelection);

    ui->mode->addItem("Human vs Human");
    ui->mode->addItem("Human vs AI");

    connect(ui->grid, &QTableWidget::cellClicked, this, &PyramidTab::onCellClicked);
    connect(ui->btnReset, &QPushButton::clicked, this, &PyramidTab::onResetClicked);
    connect(ui->mode, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &PyramidTab::onModeChanged);
}

void PyramidTab::newGame(bool ai)
{
    vsAI = ai;
    board = std::make_shared<pyramid_ttt::PyramidBoard>();
    players[0] = std::make_shared<bgf::Player<char>>("Player 1 (X)", 'X', bgf::PlayerType::HUMAN);
    if (vsAI) {
        players[1] = std::make_shared<pyramid_ttt::PyramidMinimaxPlayer>("AI (O)", 'O');
    } else {
        players[1] = std::make_shared<bgf::Player<char>>("Player 2 (O)", 'O', bgf::PlayerType::HUMAN);
    }
    players[0]->set_board_ptr(board.get());
    players[1]->set_board_ptr(board.get());
    currentTurn = 0;
    gameOver = false;
}

void PyramidTab::updateUI()
{
    QFont font;
    font.setPointSize(24);
    font.setBold(true);

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 5; ++c) {
            char ch = board->get_cell(r, c);
            QTableWidgetItem *item = new QTableWidgetItem();
            item->setTextAlignment(Qt::AlignCenter);
            item->setFont(font);

            if (ch == '#') {
                item->setFlags(Qt::NoItemFlags);
                item->setBackground(QColor("#11111b"));
                item->setText("");
            } else {
                item->setText(ch == ' ' ? "" : QString(ch));
                if (ch == 'X') item->setForeground(QColor("#89b4fa"));
                else if (ch == 'O') item->setForeground(QColor("#f38ba8"));
            }
            ui->grid->setItem(r, c, item);
        }
    }

    if (!gameOver) {
        ui->status->setText(QString::fromStdString(players[currentTurn]->get_name() + "'s turn"));
        ui->grid->setEnabled(true);
    } else {
        ui->grid->setEnabled(false);
    }
}

void PyramidTab::checkGameState()
{
    if (board->is_win(*players[currentTurn])) {
        gameOver = true;
        QString msg = QString::fromStdString(players[currentTurn]->get_name() + " wins!");
        ui->status->setText("Game over");
        updateUI();
        QMessageBox::information(this, "Pyramid X-O", msg);
    } else if (board->is_draw(*players[currentTurn])) {
        gameOver = true;
        ui->status->setText("Game over");
        updateUI();
        QMessageBox::information(this, "Pyramid X-O", "Draw!");
    } else {
        currentTurn = 1 - currentTurn;
        updateUI();
    }
}

void PyramidTab::onCellClicked(int row, int col)
{
    if (gameOver) return;

    bgf::Move<char> move(row, col, players[currentTurn]->get_symbol());
    if (!board->update_board(move)) return;

    checkGameState();

    if (!gameOver && vsAI && currentTurn == 1) {
        auto aiMove = players[1]->choose_move();
        if (aiMove.has_value()) {
            board->update_board(*aiMove);
            checkGameState();
        }
    }
}

void PyramidTab::onResetClicked()
{
    newGame(ui->mode->currentIndex() == 1);
    updateUI();
}

void PyramidTab::onModeChanged(int idx)
{
    newGame(idx == 1);
    updateUI();
}