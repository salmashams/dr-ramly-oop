#include "numericaltab.h"
#include "ui_numericaltab.h"

#include <QColor>
#include <QFont>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

NumericalTab::NumericalTab(QWidget *parent)
    : QWidget(parent), ui(new Ui::NumericalTab)
{
    ui->setupUi(this);
    setupUi();
    newGame(false);
    updateUI();
}

NumericalTab::~NumericalTab() { delete ui; }

void NumericalTab::setupUi()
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

    connect(ui->grid, &QTableWidget::cellClicked, this, &NumericalTab::onCellClicked);
    connect(ui->btnReset, &QPushButton::clicked, this, &NumericalTab::onResetClicked);

    ui->mode->clear();
    ui->mode->addItems({"Human vs Human", "Human vs AI"});
    connect(ui->mode, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &NumericalTab::onModeChanged);

    connect(ui->numPicker, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int){ /* selection only, nothing to redraw */ });
}

void NumericalTab::newGame(bool ai)
{
    vsAI = ai;
    turn = 0;
    gameOver = false;

    board.reset();
    board = std::make_unique<numerical_ttt::NumericalBoard>();

    players[0] = std::make_shared<bgf::Player<int>>(
        "Player 1 (Odd)", 1, bgf::PlayerType::HUMAN);

    if (vsAI)
        players[1] = std::make_shared<bgf::RandomPlayer<int>>("AI (Even)", 2);
    else
        players[1] = std::make_shared<bgf::Player<int>>(
            "Player 2 (Even)", 2, bgf::PlayerType::HUMAN);

    for (auto& p : players)
        if (p) p->set_board_ptr(board.get());
}

int NumericalTab::cell(int r, int c) const
{
    return board->get_board_matrix()[r][c];
}

int NumericalTab::currentNumber() const
{
    return ui->numPicker->currentText().toInt();
}

void NumericalTab::refreshNumberPicker()
{
    ui->numPicker->clear();
    if (gameOver) {
        ui->numPicker->setEnabled(false);
        return;
    }

    bool oddTurn = (players[turn]->get_symbol() == 1);
    for (int n = 1; n <= 9; ++n) {
        if (oddTurn && (n % 2 == 1) && board->is_number_available(n))
            ui->numPicker->addItem(QString::number(n));
        if (!oddTurn && (n % 2 == 0) && board->is_number_available(n))
            ui->numPicker->addItem(QString::number(n));
    }
    ui->numPicker->setEnabled(ui->numPicker->count() > 0);
}

void NumericalTab::updateUI()
{
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            QTableWidgetItem* it = ui->grid->item(r, c);
            if (!it) { it = new QTableWidgetItem(); ui->grid->setItem(r, c, it); }

            int val = cell(r, c);
            it->setText(val == 0 ? QString() : QString::number(val));
            it->setTextAlignment(Qt::AlignCenter);

            QFont f = it->font();
            f.setPointSize(28);
            f.setBold(true);
            it->setFont(f);

            if (val != 0) {
                // Optional: color odd vs even numbers
                it->setForeground((val % 2 != 0) ? QColor("#89b4fa")
                                                 : QColor("#f38ba8"));
            } else {
                it->setForeground(QColor("#cdd6f4"));
            }
        }
    }

    if (gameOver) {
        ui->status->setText("Game over");
        ui->grid->setEnabled(false);
        ui->numPicker->setEnabled(false);
    } else {
        ui->grid->setEnabled(true);
        ui->status->setText(QString("Turn: %1")
            .arg(QString::fromStdString(players[turn]->get_name())));
        refreshNumberPicker();
    }
}

void NumericalTab::onCellClicked(int row, int col)
{
    if (gameOver) return;
    if (ui->numPicker->count() == 0) return;

    int num = currentNumber();
    int sym = players[turn]->get_symbol();

    bgf::Move<int> m(row, col, num);
    if (!board->update_board(m)) return;

    if (board->is_win(*players[turn]) || board->is_draw(*players[turn])) {
        gameOver = true;
    } else {
        turn = 1 - turn;
    }

    if (!gameOver && vsAI &&
        players[turn]->get_type() == bgf::PlayerType::AI) {
        auto mv = players[turn]->choose_move();
        if (mv) {
            board->update_board(*mv);
            if (board->is_win(*players[turn]) || board->is_draw(*players[turn]))
                gameOver = true;
            else
                turn = 1 - turn;
        }
    }

    updateUI();

    if (gameOver) {
        QString msg = "Draw!";
        if (board->is_win(*players[0]))
            msg = QString::fromStdString(players[0]->get_name()) + " wins!";
        else if (board->is_win(*players[1]))
            msg = QString::fromStdString(players[1]->get_name()) + " wins!";
        QMessageBox::information(this, "Numerical Tic-Tac-Toe", msg);
    }
}

void NumericalTab::onResetClicked()
{
    newGame(ui->mode->currentIndex() == 1);
    updateUI();
}

void NumericalTab::onModeChanged(int idx)
{
    newGame(idx == 1);
    updateUI();
}
