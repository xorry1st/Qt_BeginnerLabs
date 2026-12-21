#ifndef MYPIC_H
#define MYPIC_H

#include <QWidget>
#include <QPainter>
#include <QDebug>

enum PicVar {INDEP, SCALED, CROPPED};

class MyPic : public QWidget
{
    Q_OBJECT
    QPixmap m_pixmap;
    double m_scale;
    PicVar m_variantPic;
public:
    explicit MyPic(QWidget *parent = nullptr);
    int variantPic(){return static_cast<int>(m_variantPic);}
signals:

    // QWidget interface
public slots:
    void changeScale(int scale);
    void picVariantChange(int var);
protected:
    virtual void paintEvent(QPaintEvent *event);
};

#endif // MYPIC_H
