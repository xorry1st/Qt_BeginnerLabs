#include "sigslot.h"
#include <QDebug>

SigSlot::SigSlot(QWidget *parent)
    : QWidget(parent)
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
    QHBoxLayout* layout_panel   = createHBoxLayout(m_frame);
    QVBoxLayout* layout_buttons = new QVBoxLayout();

    layout_panel->addWidget(m_spinbox);
    layout_panel->addWidget(m_slider);
    layout_panel->addWidget(m_linedit);
    layout_panel->addWidget(m_label);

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
    this->dumpObjectTree();
    m_frame->dumpObjectTree();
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
    return linedit;
}
QLabel* SigSlot::createLabel(QWidget* parent){
    QLabel * label = new QLabel(parent);
    label->setText("X");
    label->setFrameStyle(QFrame::Box);
    label->setMaximumHeight(label->sizeHint().height());\
    label->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    return label;
}
QSpinBox* SigSlot::createSpinBox(QWidget* parent){
    QSpinBox * spinbox = new QSpinBox(parent);
    spinbox->setRange(0,50);
    spinbox->setFixedSize(spinbox->sizeHint());
    return spinbox;
}
QSlider* SigSlot::createSlider(QWidget* parent){
    QSlider* slider = new QSlider(parent);
    slider->setOrientation(Qt::Horizontal);
    slider->setRange(0,50);
    slider->setTickPosition(QSlider::TicksBelow);
    slider->setTickInterval(12);
    return slider;
}
QHBoxLayout* SigSlot::createHBoxLayout(QWidget* parent){
    QHBoxLayout* layout = new QHBoxLayout(parent);
    return layout;
}

QComboBox* SigSlot::createComboBox(QWidget* parent){
    QComboBox* cmbbx = new QComboBox(parent);
    // ДОБАВИТЬ логику для настройки списка компоновок
    return cmbbx;
}

void SigSlot::textToInt(const QString& text){
    qDebug()<<"textToInt";
    bool ok = false;
    int value = text.toInt(&ok);
    if (!ok) return;
    m_slider->setValue(value);
}


