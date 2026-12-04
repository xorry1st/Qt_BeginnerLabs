#include "rectpainter.h"

RectPainter::RectPainter(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("Rectangle Painter");
}

RectPainter::~RectPainter()
{
}



void RectPainter::mousePressEvent(QMouseEvent *event)
{
    qDebug()<<"mousePressEvent";
    if (event->button() == Qt::RightButton){
        m_rectBuf.setTopLeft(event->pos());
    }
}

void RectPainter::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton){

    }
}

void RectPainter::mouseMoveEvent(QMouseEvent *event)
{
    qDebug()<<"mouseMoveEvent";
    if (event->buttons() & Qt::RightButton){
        m_rectBuf.setBottomRight(event->pos());
        update();
    }
}


void RectPainter::paintEvent(QPaintEvent *event)
{
    painter.begin(this);
    painter.setPen(QPen(Qt::red, 2));

    painter.end();
}
