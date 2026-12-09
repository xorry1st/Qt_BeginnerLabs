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
        m_vrect.push_back(QRect(event->pos(), event->pos()));
    }
    else if(event->button() == Qt::LeftButton){
        m_prevpos = event->pos();
        QVector<QRect>::iterator it = m_vrect.begin();
        while(it != m_vrect.end()){
            if(it->contains(event->pos())){
                qDebug()<<"mousePressEvent_left";
                isSelected = true;
                m_rectInd = it - m_vrect.begin();
                update();
                break;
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
    else if ((event->button() == Qt::LeftButton) && isSelected){
        qDebug()<<"mouseReleaseEvent_left";
        isSelected = false;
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
        QPoint delta = event->pos() - m_prevpos;
        m_vrect[m_rectInd].translate(delta);
        m_prevpos = event->pos();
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
            if ((it - m_vrect.begin()) == m_rectInd){
                painter.setPen(QPen(Qt::red, 2, Qt::DashLine));
                painter.drawRect(*it);
            }
            else{
                painter.setPen(QPen(Qt::red, 2, Qt::SolidLine));
                painter.drawRect(*it);
            }
            it++;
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
