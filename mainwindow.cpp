#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "fourtabe.h"
#include "numericaltab.h"

#include "SusTab.h"
// #include "Game2Tab.h"   // uncomment when Member B is ready
// #include "Game3Tab.h"   // uncomment when Member C is ready

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->tabs->addTab(new SusTab(this), "SUS");
    ui->tabs->addTab(new FourTabe(this), "Four-in-a-Row");
    ui->tabs->addTab(new NumericalTab(this), "Numerical");
    // ui->tabs->addTab(new Game2Tab(this), "Game 2");
    // ui->tabs->addTab(new Game3Tab(this), "Game 3");
}

MainWindow::~MainWindow()
{
    delete ui;
}
