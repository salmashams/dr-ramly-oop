#include "fourbyfourtab.h"
#include "ui_fourbyfourtab.h"
#include <QColor>
#include <QFont>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

FourByFourTab::FourByFourTab(QWidget *parent)
    : QWidget(parent), ui(new Ui::FourByFourTab)
{
    ui->setupUi(this);
    setupUi();
    newGame(false);
    updateUI();
}

FourByFourTab::~FourByFourTab() { delete ui; }

void FourByFourTab::setupUi()
{
    ui->grid->setRowCount(4);
    ui->grid->setColumnCount(4);
    ui->grid->horizontalHeader()->setVisible(false);
    ui->grid->verticalHeader()->setVisible(false);
    ui->grid->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->grid->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->grid->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->grid->setSelectionMode(QAbstractItemView::NoSelection);

    ui->mode->addItem("Human vs Human");
    ui->mode->addItem("Human vs AI");

    connect(ui->grid, &QTableWidget::cellClicked, this, &FourByFourTab::onCellClicked);
    connect(ui->btnReset, &QPushButton::clicked, this, &FourByFourTab::onResetClicked);
    connect(ui->mode, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &FourByFourTab::onModeChanged);
}

void FourByFourTab::newGame(bool ai)
{
    vsAI = ai;
    board = std::make_shared<ttt_4x4::Board4x4>();
    players[0] = std::make_shared<bgf::Player<char>>("Player 1 (X)", 'X', bgf::PlayerType::HUMAN);
    if (vsAI) {
        players[1] = std::make_shared<ttt_4x4::SmartPlayer4x4>("AI (O)", 'O');
    } else {
        players[1] = std::make_shared<bgf::Player<char>>("Player 2 (O)", 'O', bgf::PlayerType::HUMAN);
    }
    players[0]->set_board_ptr(board.get());
    players[1]->set_board_ptr(board.get());
    currentTurn = 0;
    gameOver = false;
    selectedRow = -1;
    selectedCol = -1;
}

void FourByFourTab::updateUI()
{
    QFont font;
    font.setPointSize(24);
    font.setBold(true);

    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            char ch = board->get_cell(r, c);
            QTableWidgetItem *item = new QTableWidgetItem(ch == ' ' ? "" : QString(ch));
            item->setTextAlignment(Qt::AlignCenter);
            item->setFont(font);
            if (ch == 'X') item->setForeground(QColor("#89b4fa"));
            else if (ch == 'O') item->setForeground(QColor("#f38ba8"));

            if (r == selectedRow && c == selectedCol) {
                item->setBackground(QColor("#45475a"));
            }
            ui->grid->setItem(r, c, item);
        }
    }

    if (!gameOver) {
        QString extra = (selectedRow != -1) ? " — click adjacent empty cell" : " — select your piece";
        ui->status->setText(QString::fromStdString(players[currentTurn]->get_name()) + extra);
        ui->grid->setEnabled(true);
    } else {
        ui->grid->setEnabled(false);
    }
}

void FourByFourTab::checkGameState()
{
    if (board->is_win(*players[currentTurn])) {
        gameOver = true;
        QString msg = QString::fromStdString(players[currentTurn]->get_name() + " wins!");
        ui->status->setText("Game over");
        updateUI();
        QMessageBox::information(this, "4x4 Moving X-O", msg);
    } else if (board->is_draw(*players[currentTurn])) {
        gameOver = true;
        ui->status->setText("Game over");
        updateUI();
        QMessageBox::information(this, "4x4 Moving X-O", "Draw!");
    } else {
        currentTurn = 1 - currentTurn;
        updateUI();
    }
}

void FourByFourTab::onCellClicked(int row, int col)
{
    if (gameOver) return;

    char currentSym = players[currentTurn]->get_symbol();
    char clickedCell = board->get_cell(row, col);

    if (selectedRow == -1) {
        if (clickedCell == currentSym) {
            selectedRow = row;
            selectedCol = col;
            updateUI();
        }
        return;
    }

    if (clickedCell == currentSym) {
        selectedRow = row;
        selectedCol = col;
        updateUI();
        return;
    }

    int fromIdx = selectedRow * 4 + selectedCol;
    int toIdx = row * 4 + col;
    bgf::Move<char> move(fromIdx, toIdx, currentSym);

    if (board->update_board(move)) {
        selectedRow = -1;
        selectedCol = -1;
        checkGameState();

        if (!gameOver && vsAI && currentTurn == 1) {
            auto aiMove = players[1]->choose_move();
            if (aiMove.has_value()) {
                board->update_board(*aiMove);
                checkGameState();
            }
        }
    }
}

void FourByFourTab::onResetClicked()
{
    newGame(ui->mode->currentIndex() == 1);
    updateUI();
}

void FourByFourTab::onModeChanged(int idx)
{
    newGame(idx == 1);
    updateUI();
}
