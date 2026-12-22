#ifndef MYSCENE_H
#define MYSCENE_H

#include <QWidget>
#include <QGraphicsScene>
#include <QAbstractGraphicsShapeItem>

class MyScene : public QGraphicsScene
{
    Q_OBJECT
    QAbstractGraphicsShapeItem* m_current;
    QColor m_curColor;
    QBrush m_curBrush;
    size_t m_curWidth;
    Qt::PenStyle m_curPenStyle;
    bool m_isDrawing;
    QPointF* m_startPoint;
public:
    explicit MyScene(QWidget *parent = nullptr);

signals:

protected:
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *event);
    virtual void mouseMoveEvent(QGraphicsSceneMouseEvent *event);
    virtual void mouseReleaseEvent(QGraphicsSceneMouseEvent *event);
};

#endif // MYSCENE_H
