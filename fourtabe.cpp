#include "fourtabe.h"
#include "ui_fourtabe.h"

#include <QColor>
#include <QFont>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

FourTabe::FourTabe(QWidget *parent)
    : QWidget(parent), ui(new Ui::FourTabe)
{
    ui->setupUi(this);
    setupUi();
    newGame(false);
    updateUI();
}

FourTabe::~FourTabe() { delete ui; }

void FourTabe::setupUi()
{
    ui->grid->setRowCount(6);
    ui->grid->setColumnCount(7);
    ui->grid->horizontalHeader()->setVisible(false);
    ui->grid->verticalHeader()->setVisible(false);
    ui->grid->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->grid->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->grid->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->grid->setSelectionMode(QAbstractItemView::NoSelection);

    for (int r = 0; r < 6; ++r)
        for (int c = 0; c < 7; ++c)
            ui->grid->setItem(r, c, new QTableWidgetItem(""));

    connect(ui->grid, &QTableWidget::cellClicked, this, &FourTabe::onCellClicked);
    connect(ui->btnReset, &QPushButton::clicked, this, &FourTabe::onResetClicked);

    ui->mode->clear();
    ui->mode->addItems({"Human vs Human", "Human vs AI"});
    connect(ui->mode, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &FourTabe::onModeChanged);
}

void FourTabe::newGame(bool ai)
{
    vsAI = ai;
    turn = 0;
    gameOver = false;

    board.reset();
    board = std::make_unique<four_in_a_row::FourBoard>();

    players[0] = std::make_shared<bgf::Player<char>>(
        "Player 1", 'X', bgf::PlayerType::HUMAN);

    if (vsAI)
        players[1] = std::make_shared<four_in_a_row::FourSimpleAI>("AI", 'O');
    else
        players[1] = std::make_shared<bgf::Player<char>>(
            "Player 2", 'O', bgf::PlayerType::HUMAN);

    for (auto& p : players)
        if (p) p->set_board_ptr(board.get());
}

char FourTabe::cell(int r, int c) const
{
    return board->get_board_matrix()[r][c];
}

void FourTabe::updateUI()
{
    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 7; ++c) {
            QTableWidgetItem* it = ui->grid->item(r, c);
            if (!it) { it = new QTableWidgetItem(); ui->grid->setItem(r, c, it); }

            char ch = cell(r, c);
            it->setText(ch == ' ' ? QString() : QString(QChar(ch)));
            it->setTextAlignment(Qt::AlignCenter);

            QFont f = it->font();
            f.setPointSize(24);
            f.setBold(true);
            it->setFont(f);

            if (ch == 'X')      it->setForeground(QColor("#89b4fa"));
            else if (ch == 'O') it->setForeground(QColor("#f38ba8"));
            else                it->setForeground(QColor("#cdd6f4"));
        }
    }

    if (gameOver) {
        ui->status->setText("Game over");
        ui->grid->setEnabled(false);
    } else {
        ui->grid->setEnabled(true);
        ui->status->setText(QString("Turn: %1 (%2)")
            .arg(QString::fromStdString(players[turn]->get_name()))
            .arg(QChar(players[turn]->get_symbol())));
    }
}

void FourTabe::onCellClicked(int row, int col)
{
    Q_UNUSED(row);
    if (gameOver) return;

    char sym = players[turn]->get_symbol();
    bgf::Move<char> m(0, col, sym);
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
        QMessageBox::information(this, "Four-in-a-Row", msg);
    }
}

void FourTabe::onResetClicked()
{
    newGame(ui->mode->currentIndex() == 1);
    updateUI();
}

void FourTabe::onModeChanged(int idx)
{
    newGame(idx == 1);
    updateUI();
}
