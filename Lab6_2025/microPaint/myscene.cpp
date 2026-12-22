#include "myscene.h"

MyScene::MyScene(QWidget *parent) : QGraphicsScene(parent),
    m_curWidth(1),
    m_isDrawing(false),
    m_curColor(Qt::red),
    m_curBrush(Qt::red),
    m_curPenStyle(Qt::SolidLine)
{
    setSceneRect(QRectF(0,0,500,500));
}


void MyScene::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
}

void MyScene::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
}

void MyScene::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
}
