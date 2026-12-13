#ifndef SIGSLOT_H
#define SIGSLOT_H

#include <QWidget>
#include <QPushButton>
#include <QFrame>
#include <QLineEdit>
#include <QLabel>
#include <QSpinBox>
#include <QSlider>
#include <QLayout>
#include <QBoxLayout>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QComboBox>

class SigSlot : public QWidget
{
    Q_OBJECT
    QFrame*     m_frame;
    QLineEdit*  m_linedit;
    QLabel*     m_label;
    QSpinBox*   m_spinbox;
    QSlider*    m_slider;
    QComboBox*  m_comboBox;
    QPushButton* m_enDisBtn;
    QPushButton* m_changeStyleBtn;
    enum layoutType {Horizontal, Vertical, Grid};
    layoutType m_enumLayout;
    QLayout* m_panellayout;
public:
    SigSlot(QWidget *parent = 0);
    QLayout*     createLayout(layoutType ltype);
    QHBoxLayout* createHBoxLayout(QWidget* parent);
    QVBoxLayout* createVBoxLayout(QWidget* parent);
    QGridLayout* createGridLayout(QWidget* parent);
    QFrame*      createFrame(QWidget* parent);
    QLabel*      createLabel(QWidget* parent);
    QLineEdit*   createLineEdit(QWidget* parent);
    QSpinBox*    createSpinBox(QWidget* parent);
    QSlider*     createSlider(QWidget* parent);
    QPushButton* createPushButton(QWidget* parent);
    QComboBox*   createComboBox(QWidget* parent);
    void         panelAddWidgets();
    void         deleteCurPaneleLayout();
    ~SigSlot();
public slots:
    void textToInt(const QString& text);
    void changeLayout(int layout);
};

#endif // SIGSLOT_H
