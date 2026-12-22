#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_scene = new MyScene();
    ui->graphicsViewL->setScene(m_scene);
}

MainWindow::~MainWindow()
{
    delete ui;
}

