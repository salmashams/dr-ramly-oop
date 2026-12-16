#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "fourtabe.h"
#include "numericaltab.h"
#include "SusTab.h"
#include "xotab.h"
#include "pyramidtab.h"
#include "fourbyfourtab.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->tabs->addTab(new SusTab(this), "SUS");
    ui->tabs->addTab(new FourTabe(this), "Four-in-a-Row");
    ui->tabs->addTab(new NumericalTab(this), "Numerical");
    ui->tabs->addTab(new XOTab(this), "Classic X-O");
    ui->tabs->addTab(new PyramidTab(this), "Pyramid");
    ui->tabs->addTab(new FourByFourTab(this), "4x4 Moving");
}

MainWindow::~MainWindow()
{
    delete ui;
}
