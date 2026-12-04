#include "widget.h"

#define N_LINE 4

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    QString icon_file = "./Images_lab2/icon1.ico";
    QString backgr_icon = "./Images_lab2/WomanAndDog.jpg";
    QString curs_icon = "./Images_lab2/cursor1.cur";

    setWindowTitle(QObject::tr("Spider"));

    if (QFile::exists(icon_file)){
        QIcon icon(icon_file);
        setWindowIcon(icon);
    }
    else{
        qDebug() << "File" << icon_file << "not found!";
    }

    QPalette pal;
    QPixmap pix;
    QBrush brsh;
    if (QFile::exists(backgr_icon)){
        pix = QPixmap(backgr_icon);
        brsh = QBrush(pix);
        pal.setBrush(QPalette::Inactive, QPalette::Window, brsh);
    }
    else{
       qDebug() << QObject::tr("File") << backgr_icon << QObject::tr("not found!");
    }
    setPalette(pal);
    setWindowOpacity(0.85);

    QPixmap curs_pix(curs_icon);
    curs_pix.setMask(QBitmap(curs_icon));

    pspCursor = new QCursor(curs_pix);
    setCursor(*pspCursor);

    screen = QGuiApplication::primaryScreen();
    move(screen->availableGeometry().center().x(), screen->availableGeometry().center().y());

    //setFixedSize(QPixmap(backgr_icon).size());

}

Widget::~Widget()
{
    delete pspCursor;
}


void Widget::mousePressEvent(QMouseEvent *event)
{
    qDebug()<<"mousePressEvent";
    if (event->button() == Qt::LeftButton){
        m_curpoint = event->pos();
        isDrawing = true;

        update();
        if ((event->modifiers() == Qt::ControlModifier)){

#if 1
            QString str;
            QTextStream txtstream(&str);
            txtstream << "x=" <<  event->pos().x() << " y=" <<  event->pos().y();
#endif
#if 0
            QString strX = QString().setNum(pnt.x());
            QString strY = QString().setNum(pnt.y());
            QString str = "x="+strX+"y="+strY;
#endif
            QToolTip::showText(event->globalPos(),str);
        }

    }
}

void Widget::paintEvent(QPaintEvent *event)
{
    if (isDrawing){

        QPainter painter(this);
        QPen pen(Qt::red, 2, Qt::DashLine);
        painter.setPen(pen);
        QVector<QLine> vecl(N_LINE);
        vecl.push_back(QLine(m_curpoint, rect().topLeft()));
        vecl.push_back(QLine(m_curpoint, rect().topRight()));
        vecl.push_back(QLine(m_curpoint, rect().bottomRight()));
        vecl.push_back(QLine(m_curpoint, rect().bottomLeft()));
        painter.drawLines(vecl);
    }
}


void Widget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton){
        isDrawing = false;
        update();
    }
}


void Widget::mouseMoveEvent(QMouseEvent *event)
{
    static bool onFrame = false;
    m_curpoint = event->pos();
    if((event->buttons() & Qt::LeftButton) && !onFrame){
        QPoint curs_pos = mapFromGlobal(pspCursor->pos());
        if (!rect().contains(curs_pos)){
            int x_lim = std::max(std::min(curs_pos.x(), rect().width()),0);
            int y_lim = std::max(std::min(curs_pos.y(), rect().height()), 0);
            pspCursor->setPos(mapToGlobal(QPoint(x_lim, y_lim)));
        }
        m_curpoint = event->pos();
        update();
    }
}


void Widget::resizeEvent(QResizeEvent *event)
{
    QString str;
    QTextStream txtstream(&str);
    txtstream << windowTitle() << QObject::tr(": width=") << frameGeometry().width() << QObject::tr(" height=") << frameGeometry().height();
    setWindowTitle(str);

}
