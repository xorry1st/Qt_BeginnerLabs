#include "rectpainter.h"

RectPainter::RectPainter(QWidget *parent)
    : QWidget(parent), isSelected(false)
{
    setWindowTitle("Rectangle Painter");
    setPalette(QPalette(Qt::white));
}

RectPainter::~RectPainter()
{
}



void RectPainter::mousePressEvent(QMouseEvent *event)
{
    qDebug()<<"mousePressEvent";
    if (event->button() == Qt::RightButton){
        m_rectBuf.setTopLeft(event->pos());
        m_vrect.push_back(m_rectBuf);
    }
    else if(event->button() == Qt::LeftButton){

        QVector<QRect>::iterator it = m_vrect.begin();
        while(it != m_vrect.end()){
            if(it->contains(event->pos())){
                qDebug()<<"mousePressEvent_left";
                isSelected = true;
                m_rectBuf = *it;
                update();
            }
            it++;
        }
    }
}

void RectPainter::mouseReleaseEvent(QMouseEvent *event)
{
    qDebug()<<"mouseReleaseEvent";
    if (event->button() == Qt::RightButton){
        m_vrect[m_vrect.size()-1].setBottomRight(event->pos());
        update();
    }
    else if ((event->button() == Qt::LeftButton)&& isSelected){
        // ДОБАВИТЬ логику для сохранения позиции передвинутого прямоугольника
        qDebug()<<"mouseReleaseEvent_left";
        update();
    }
}

void RectPainter::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::RightButton){
        qDebug()<<"mouseMoveEvent";
        m_vrect[m_vrect.size()-1].setBottomRight(event->pos());
        update();
    }
    else if ((event->buttons() & Qt::LeftButton) && isSelected){
        // ДОБАВИТЬ логику для изменения координат выбранного пр-ка
        qDebug()<<"mouseMoveEvent_left";
        update();
    }
}


void RectPainter::paintEvent(QPaintEvent *event)
{
    if (isSelected){
        qDebug()<<"paintEvent_left";
        painter.begin(this);
        QVector<QRect>::iterator it = m_vrect.begin();
        while(it != m_vrect.end()){
            if (*it == m_rectBuf){
                painter.setPen(QPen(Qt::red, 2, Qt::DashLine));
                painter.drawRect(*it);
                break;
            }
            painter.setPen(QPen(Qt::red, 2, Qt::SolidLine));
            painter.drawRect(*it);
        }
        painter.end();
    }
    else {
        qDebug()<<"paintEvent";
        painter.begin(this);
        painter.setPen(QPen(Qt::red,2));
        painter.drawRects(m_vrect);
        painter.end();
    }

}
