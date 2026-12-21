#include "mymainwindow.h"
#include "ui_mymainwindow.h"

MyMainWindow::MyMainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MyMainWindow)
{
    ui->setupUi(this);
    QIntValidator* valid = new QIntValidator(0,99,ui->lineEdit);
    ui->lineEdit->setValidator(valid);

    ui->comboBox->addItem("Independent");
    ui->comboBox->addItem("Scaled");
    ui->comboBox->addItem("Cropped");
    ui->comboBox->setCurrentIndex(ui->Picture->variantPic());
    QObject::connect(ui->horizontalSlider, SIGNAL(valueChanged(int)), this, SLOT(intToText(int)));
    QObject::connect(this, SIGNAL(changedText(QString)), ui->lineEdit, SLOT(setText(QString)));
    QObject::connect(ui->lineEdit, SIGNAL(textChanged(QString)),this, SLOT(textToInt(QString)));
    QObject::connect(this, SIGNAL(changedVal(int)), ui->spinBox, SLOT(setValue(int)));

    QObject::connect(ui->horizontalSlider, SIGNAL(valueChanged(int)), ui->Picture, SLOT(changeScale(int)));

    QObject::connect(ui->comboBox, SIGNAL(currentIndexChanged(int)), ui->Picture, SLOT(picVariantChange(int)));

    ui->horizontalSlider->setValue(100);
}

void MyMainWindow::textToInt(QString text){
    bool ok = false;
    int val = text.toInt(&ok);
    emit changedVal(val);
}

void MyMainWindow::intToText(int value){
    QString text(QString::number(value));
    emit changedText(text);
}

MyMainWindow::~MyMainWindow()
{
    delete ui;
}

void MyMainWindow::on_actionAbout_triggered()
{
    QMessageBox::about(this, "Informastion", "Author: Peshkov N.S.\nCourse: Qt10\nYear: 2026");
}
