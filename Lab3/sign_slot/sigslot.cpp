#include "sigslot.h"
#include <QDebug>

SigSlot::SigSlot(QWidget *parent)
    : QWidget(parent), m_enumLayout(Grid)
{
    m_frame    = createFrame(this);
    m_linedit  = createLineEdit(m_frame);
    m_label    = createLabel(m_frame);
    m_spinbox  = createSpinBox(m_frame);
    m_slider   = createSlider(m_frame);
    m_comboBox = createComboBox(this);
    m_enDisBtn = new QPushButton("Disable", this);
    m_changeStyleBtn = new QPushButton("Fusion syle", this);
    QPushButton* pushbtn = new QPushButton("Exit", this);
    pushbtn->setFixedSize(pushbtn->sizeHint());
    m_enDisBtn->setFixedSize(m_enDisBtn->sizeHint());
    m_changeStyleBtn->setFixedSize(m_changeStyleBtn->sizeHint());

    QHBoxLayout* layout_main    = new QHBoxLayout(this);

    m_panellayout = createLayout(m_enumLayout);
    //QHBoxLayout* layout_panel = createHBoxLayout(m_frame);
    QVBoxLayout* layout_buttons = new QVBoxLayout();

    panelAddWidgets();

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

    QObject::connect(m_comboBox, SIGNAL(currentIndexChanged(int)), this, SLOT(changeLayout(int)));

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
    QGridLayout* grid = new QGridLayout(parent);

    return grid;
}

QComboBox* SigSlot::createComboBox(QWidget* parent){
    QComboBox* cmbbx = new QComboBox(parent);
    // ДОБАВИТЬ логику для настройки списка компоновок
    cmbbx->addItem("HBoxLayout");
    cmbbx->addItem("VBoxLayout");
    cmbbx->addItem("GridLayout");
    cmbbx->setCurrentIndex(static_cast<int>(m_enumLayout));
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

void SigSlot::panelAddWidgets(){
    if ((m_enumLayout == Vertical) || (m_enumLayout == Horizontal)){
        QBoxLayout* box = qobject_cast<QBoxLayout*>(m_panellayout);
        box->addWidget(m_spinbox, 0, Qt::AlignHCenter);
        box->addWidget(m_slider, 0, Qt::AlignHCenter);
        box->addWidget(m_linedit, 0, Qt::AlignHCenter);
        box->addWidget(m_label, 0, Qt::AlignHCenter);
    }
    else{
        QGridLayout* grid = qobject_cast<QGridLayout*>(m_panellayout);
        grid->addWidget(m_spinbox, 0, 0, Qt::AlignHCenter);
        grid->addWidget(m_slider, 0, 1, Qt::AlignHCenter);
        grid->addWidget(m_linedit, 1, 0, Qt::AlignHCenter);
        grid->addWidget(m_label, 1, 1, Qt::AlignHCenter);
    }
}

void SigSlot::deleteCurPaneleLayout(){
    if (qobject_cast<QHBoxLayout*>(m_panellayout)){

    }
    else if (qobject_cast<QVBoxLayout*>(m_panellayout)){

    }
    else{

    }
}

void SigSlot::changeLayout(int layout){
    switch (layout){
    case 0: // Horizontal
        m_enumLayout = Horizontal;
        break;
    case 1: // Vertical
        m_enumLayout = Vertical;
        break;
    case 2: // Grid
        m_enumLayout = Grid;
        break;
    }
    delete m_panellayout;
    m_panellayout = createLayout(m_enumLayout);
    panelAddWidgets();
    m_frame->setLayout(m_panellayout);
    m_panellayout->activate();
}
