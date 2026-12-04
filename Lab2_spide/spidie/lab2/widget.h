#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QDebug>
#include <QIcon>
#include <QFile>
#include <QPalette>
#include <QPixmap>
#include <QBitmap>
#include <QCursor>
#include <QGuiApplication>
#include <QScreen>
#include <QColorDialog>
#include <QFileDialog>
#include <QToolTip>
#include <QMouseEvent>
#include <QTextStream>
#include <QPainter>
#include <QVector>
#include <algorithm>

class Widget : public QWidget
{
    Q_OBJECT
    QCursor spCursor;
    QCursor* pspCursor;
    QScreen* screen;
    bool isDrawing;
    QPoint m_curpoint;
public:
    Widget(QWidget *parent = 0);
    ~Widget();

    // QWidget interface
protected:
    virtual void mousePressEvent(QMouseEvent *event);
    virtual void paintEvent(QPaintEvent *event);
    virtual void mouseReleaseEvent(QMouseEvent *event);
    virtual void mouseMoveEvent(QMouseEvent *event);
    virtual void resizeEvent(QResizeEvent *event);
};

#endif // WIDGET_H
