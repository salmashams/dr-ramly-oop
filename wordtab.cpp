#include "wordtab.h"
#include "ui_wordtab.h"

#include <QColor>
#include <QFont>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

WordTab::WordTab(QWidget *parent)
    : QWidget(parent), ui(new Ui::WordTab)
{
    ui->setupUi(this);
    setupUi();
    newGame(false);
    updateUI();
}

WordTab::~WordTab() { delete ui; }

void WordTab::setupUi()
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

    connect(ui->grid, &QTableWidget::cellClicked, this, &WordTab::onCellClicked);

    ui->letterBox->clear();
    for (char ch = 'A'; ch <= 'Z'; ++ch)
        ui->letterBox->addItem(QString(QChar(ch)));

    ui->mode->clear();
    ui->mode->addItems({"Human vs Human", "Human vs AI"});
    connect(ui->mode, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &WordTab::onModeChanged);

    connect(ui->btnReset, &QPushButton::clicked,
            this, &WordTab::onResetClicked);
}

void WordTab::newGame(bool ai)
{
    vsAI = ai;
    turn = 0;
    gameOver = false;
    winnerMsg.clear();

    board.reset();
    board = std::make_unique<WordBoard>();

    players[0] = std::make_shared<bgf::Player<char>>(
        "Player 1", '1', bgf::PlayerType::HUMAN);

    if (vsAI)
        players[1] = std::make_shared<WordAIPlayer>("AI", '2');
    else
        players[1] = std::make_shared<bgf::Player<char>>(
            "Player 2", '2', bgf::PlayerType::HUMAN);

    for (auto& p : players)
        if (p) p->set_board_ptr(board.get());
}

char WordTab::cell(int r, int c) const
{
    return board->get_board_matrix()[r][c];
}

void WordTab::updateUI()
{
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            QTableWidgetItem* it = ui->grid->item(r, c);
            if (!it) { it = new QTableWidgetItem(); ui->grid->setItem(r, c, it); }

            char ch = cell(r, c);
            it->setText(ch == ' ' ? QString() : QString(QChar(ch)));
            it->setTextAlignment(Qt::AlignCenter);

            QFont f = it->font();
            f.setPointSize(28);
            f.setBold(true);
            it->setFont(f);
            it->setForeground(QColor("#89b4fa"));
        }
    }

    if (gameOver) {
        ui->turn->setText("Game over — " + winnerMsg);
        ui->grid->setEnabled(false);
    } else {
        ui->grid->setEnabled(true);
        ui->turn->setText(QString("Turn: %1")
            .arg(QString::fromStdString(players[turn]->get_name())));
    }
}

void WordTab::onCellClicked(int row, int col)
{
    if (gameOver) return;

    QString selected = ui->letterBox->currentText();
    if (selected.isEmpty()) return;
    char chosenLetter = selected[0].toLatin1();

    bgf::Move<char> m(row, col, chosenLetter);
    if (!board->update_board(m)) return;

    if (board->is_win(*players[turn])) {
        gameOver = true;
        winnerMsg = QString("%1 wins!")
            .arg(QString::fromStdString(players[turn]->get_name()));
    } else if (board->is_draw(*players[turn])) {
        gameOver = true;
        winnerMsg = "Draw!";
    } else {
        turn = 1 - turn;
    }

    if (!gameOver && vsAI &&
        players[turn]->get_type() == bgf::PlayerType::AI) {
        auto mv = players[turn]->choose_move();
        if (mv) board->update_board(*mv);

        if (board->is_win(*players[turn])) {
            gameOver = true;
            winnerMsg = QString("%1 wins!")
                .arg(QString::fromStdString(players[turn]->get_name()));
        } else if (board->is_draw(*players[turn])) {
            gameOver = true;
            winnerMsg = "Draw!";
        } else {
            turn = 1 - turn;
        }
    }

    updateUI();

    if (gameOver) {
        QMessageBox::information(this, "Word Tic-Tac-Toe", winnerMsg);
    }
}

void WordTab::onResetClicked()
{
    newGame(ui->mode->currentIndex() == 1);
    updateUI();
}

void WordTab::onModeChanged(int idx)
{
    newGame(idx == 1);
    updateUI();
}
