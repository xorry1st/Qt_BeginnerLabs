#include "mypic.h"

#define VAR_3

MyPic::MyPic(QWidget *parent) : QWidget(parent), m_scale(100), m_variantPic(SCALED)
{
    m_pixmap.load(":/pictures/Images_lab4/Koala.jpg");
    qDebug() << "pixmap null?" << m_pixmap.isNull() << "size:" << m_pixmap.size();
}

void MyPic::changeScale(int scale){
    m_scale = static_cast<double>(scale);
    update();
}

void MyPic::picVariantChange(int var){
    m_variantPic = static_cast<PicVar>(var);
    update();
}

void MyPic::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    switch (m_variantPic){
    case INDEP:{
        painter.scale(m_scale/100, m_scale/100);
        painter.drawPixmap(QPoint(0,0), m_pixmap);
        break;
    }
    case SCALED:{
        QPixmap tmp = m_pixmap.scaled(width()*m_scale/100, height()*m_scale/100, Qt::KeepAspectRatio);
        painter.drawPixmap(QPoint(0,0), tmp);
        break;
    }
    case CROPPED:{
        QRectF target(0.0,0.0,width()*m_scale/100, height()*m_scale/100);
        QRectF source(0.0,0.0,m_pixmap.width()*m_scale/100, m_pixmap.height()*m_scale/100);
        painter.drawPixmap(target, m_pixmap, source);
        break;
    }
    default:{
        QPixmap tmp = m_pixmap.scaled(width()*m_scale/100, height()*m_scale/100, Qt::KeepAspectRatio);
        painter.drawPixmap(QPoint(0,0), tmp);
    }
    }
//#ifdef VAR_1
//    painter.scale(m_scale/100, m_scale/100);
//    painter.drawPixmap(QPoint(0,0), m_pixmap);
//#endif
//#ifdef VAR_2
//    QPixmap tmp = m_pixmap.scaled(width()*m_scale/100, height()*m_scale/100, Qt::KeepAspectRatio);
//    painter.drawPixmap(QPoint(0,0), tmp);
//#endif
//#ifdef VAR_3
//    QRectF target(0.0,0.0,width()*m_scale/100, height()*m_scale/100);
//    QRectF source(0.0,0.0,m_pixmap.width()*m_scale/100, m_pixmap.height()*m_scale/100);
//    painter.drawPixmap(target, m_pixmap, source);
//#endif
}
