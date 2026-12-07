#ifndef RECTPAINTER_H
#define RECTPAINTER_H

#include <QDebug>
#include <QWidget>
#include <QVector>
#include <QMouseEvent>
#include <QPainter>
#include <QPixmap>

class RectPainter : public QWidget
{
    Q_OBJECT
    QRect m_rectBuf;
    QVector<QRect> m_vrect;
    QPainter painter;
    QPixmap* pixmap;
    bool isSelected;
public:
    RectPainter(QWidget *parent = nullptr);
    ~RectPainter();

    // QWidget interface
protected:
    virtual void mousePressEvent(QMouseEvent *event);
    virtual void mouseReleaseEvent(QMouseEvent *event);
    virtual void mouseMoveEvent(QMouseEvent *event);
    virtual void paintEvent(QPaintEvent *event);
};
#endif // RECTPAINTER_H
