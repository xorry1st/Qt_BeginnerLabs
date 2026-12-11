#include "sigslot.h"
#include <QDebug>

SigSlot::SigSlot(QWidget *parent)
    : QWidget(parent), m_enumLayout(Horizontal)
{
    m_frame    = createFrame(this);
    m_linedit  = createLineEdit(m_frame);
    m_label    = createLabel(m_frame);
    m_spinbox  = createSpinBox(m_frame);
    m_slider   = createSlider(m_frame);
    QPushButton* pushbtn = new QPushButton("Exit", this);
    m_enDisBtn = new QPushButton("Disable", this);
    m_changeStyleBtn = new QPushButton("Fusion syle", this);
    m_comboBox = createComboBox(this);

    QHBoxLayout* layout_main    = new QHBoxLayout(this);


    m_panellayout = createLayout(m_enumLayout);
    //QHBoxLayout* layout_panel = createHBoxLayout(m_frame);
    QVBoxLayout* layout_buttons = new QVBoxLayout();



    m_panellayout->addWidget(m_spinbox, 0, Qt::AlignHCenter);
    m_panellayout->addWidget(m_slider, 0, Qt::AlignHCenter);
    m_panellayout->addWidget(m_linedit, 0, Qt::AlignHCenter);
    m_panellayout->addWidget(m_label, 0, Qt::AlignHCenter);

    layout_buttons->addWidget(m_comboBox);
    layout_buttons->addWidget(pushbtn);
    layout_buttons->addWidget(m_enDisBtn);
    layout_buttons->addWidget(m_changeStyleBtn);

    layout_main->addWidget(m_frame);
    layout_main->addLayout(layout_buttons);

    Qt::WindowFlags flags = Qt::CustomizeWindowHint;
    flags |= Qt::Window | Qt::WindowTitleHint | Qt::WindowMinMaxButtonsHint;

    setWindowFlags(flags);
    //setLayout(layout_main);

    QObject::connect(pushbtn,SIGNAL(clicked(bool)),this,SLOT(close()));
    QObject::connect(m_linedit,SIGNAL(textChanged(QString)),this,SLOT(textToInt(QString)));
    QObject::connect(m_slider,SIGNAL(valueChanged(int)),m_spinbox,SLOT(setValue(int)));
    QObject::connect(m_spinbox, SIGNAL(valueChanged(int)),m_label,SLOT(setNum(int)));
    QObject::connect(m_spinbox, SIGNAL(textChanged(QString)),m_linedit,SLOT(setText(QString)));

    //QObject::connect()

    this->dumpObjectTree();
    //m_frame->dumpObjectTree();
}

SigSlot::~SigSlot()
{

}

QFrame* SigSlot::createFrame(QWidget* parent){
    QFrame * frame = new QFrame(parent);
    frame->setFrameStyle(QFrame::Box);
    return frame;
}

QLineEdit* SigSlot::createLineEdit(QWidget* parent){
    QLineEdit * linedit = new QLineEdit(parent);
    QIntValidator* valid = new QIntValidator(0,50,linedit);
    linedit->setValidator(valid);
    linedit->setMaxLength(6);
    linedit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    return linedit;
}
QLabel* SigSlot::createLabel(QWidget* parent){
    QLabel * label = new QLabel(parent);
    label->setText("X");
    label->setFrameStyle(QFrame::Box);
    label->setMaximumHeight(label->sizeHint().height());\
    label->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    label->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    return label;
}
QSpinBox* SigSlot::createSpinBox(QWidget* parent){
    QSpinBox * spinbox = new QSpinBox(parent);
    spinbox->setRange(0,50);
    spinbox->setFixedSize(spinbox->sizeHint());
    spinbox->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    return spinbox;
}
QSlider* SigSlot::createSlider(QWidget* parent){
    QSlider* slider = new QSlider(parent);
    slider->setOrientation(Qt::Horizontal);
    slider->setRange(0,50);
    slider->setTickPosition(QSlider::TicksBelow);
    slider->setTickInterval(12);
    slider->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    return slider;
}
QHBoxLayout* SigSlot::createHBoxLayout(QWidget* parent){
    QHBoxLayout* layout = new QHBoxLayout(parent);
    return layout;
}

QVBoxLayout* SigSlot::createVBoxLayout(QWidget* parent){
    QVBoxLayout* layout = new QVBoxLayout(parent);
    return layout;
}

QGridLayout* SigSlot::createGridLayout(QWidget* parent){

}

QComboBox* SigSlot::createComboBox(QWidget* parent){
    QComboBox* cmbbx = new QComboBox(parent);
    // ДОБАВИТЬ логику для настройки списка компоновок
    cmbbx->addItem("HBoxLayout");
    cmbbx->addItem("VBoxLayout");
    cmbbx->addItem("GridLayout");
    cmbbx->setCurrentIndex(static_cast<int>(m_panellayout));
    return cmbbx;
}

void SigSlot::textToInt(const QString& text){
    qDebug()<<"textToInt";
    bool ok = false;
    int value = text.toInt(&ok);
    if (!ok) return;
    m_slider->setValue(value);
}

QLayout* SigSlot::createLayout(layoutType ltype){
    switch(static_cast<int>(ltype)){
        case 0: return createHBoxLayout(m_frame);
        case 1: return createVBoxLayout(m_frame);
        case 2: return createGridLayout(m_frame);
        default: return createHBoxLayout(m_frame);
    }
}
