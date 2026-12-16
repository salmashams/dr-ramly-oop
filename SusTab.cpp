#include "SusTab.h"
#include "ui_SusTab.h"

#include <QColor>
#include <QFont>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

SusTab::SusTab(QWidget *parent)
    : QWidget(parent), ui(new Ui::SusTab)
{
    ui->setupUi(this);
    setupUi();
    newGame(false);
    updateUI();
}

SusTab::~SusTab() { delete ui; }

void SusTab::setupUi()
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

    connect(ui->grid, &QTableWidget::cellClicked, this, &SusTab::onCellClicked);

    ui->mode->clear();
    ui->mode->addItems({"Human vs Human", "Human vs AI"});
    connect(ui->mode, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SusTab::onModeChanged);

    connect(ui->btnReset, &QPushButton::clicked,
            this, &SusTab::onResetClicked);
}

void SusTab::newGame(bool ai)
{
    vsAI = ai;
    turn = 0;
    gameOver = false;

    board.reset();
    board = std::make_unique<sus::SUS_Board>();

    players[0] = std::make_shared<bgf::Player<char>>(
        "Player 1", 'S', bgf::PlayerType::HUMAN);

    if (vsAI)
        players[1] = std::make_shared<sus::SUS_AI_Player>("AI", 'U');
    else
        players[1] = std::make_shared<bgf::Player<char>>(
            "Player 2", 'U', bgf::PlayerType::HUMAN);

    for (auto& p : players)
        if (p) p->set_board_ptr(board.get());
}

char SusTab::cell(int r, int c) const
{
    return board->get_board_matrix()[r][c];
}

void SusTab::updateUI()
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

            if (ch == 'S')      it->setForeground(QColor("#89b4fa"));
            else if (ch == 'U') it->setForeground(QColor("#f38ba8"));
            else                it->setForeground(QColor("#cdd6f4"));
        }
    }

    ui->scoreS->setText(QString("S: %1").arg(board->get_score('S')));
    ui->scoreU->setText(QString("U: %1").arg(board->get_score('U')));

    if (gameOver) {
        int s = board->get_score('S');
        int u = board->get_score('U');
        QString res = (s > u) ? "S wins!" : (u > s) ? "U wins!" : "Draw!";
        ui->turn->setText("Game over — " + res);
        ui->grid->setEnabled(false);
    } else {
        ui->grid->setEnabled(true);
        ui->turn->setText(QString("Turn: %1 (%2)")
            .arg(QString::fromStdString(players[turn]->get_name()))
            .arg(QChar(players[turn]->get_symbol())));
    }
}

void SusTab::onCellClicked(int row, int col)
{
    if (gameOver) return;

    char sym = players[turn]->get_symbol();
    bgf::Move<char> m(row, col, sym);
    if (!board->update_board(m)) return;

    if (board->is_full()) gameOver = true;
    else turn = 1 - turn;

    if (!gameOver && vsAI &&
        players[turn]->get_type() == bgf::PlayerType::AI) {
        auto mv = players[turn]->choose_move();
        if (mv) board->update_board(*mv);
        if (board->is_full()) gameOver = true;
        else turn = 1 - turn;
    }

    updateUI();

    if (gameOver) {
        int s = board->get_score('S');
        int u = board->get_score('U');
        QString res = (s > u) ? "S wins!" : (u > s) ? "U wins!" : "Draw!";
        QMessageBox::information(this, "SUS", res);
    }
}

void SusTab::onResetClicked()
{
    newGame(ui->mode->currentIndex() == 1);
    updateUI();
}

void SusTab::onModeChanged(int idx)
{
    newGame(idx == 1);
    updateUI();
}
