#ifndef RECTPAINTER_H
#define RECTPAINTER_H

#include <QWidget>

class RectPainter : public QWidget
{
    Q_OBJECT

public:
    RectPainter(QWidget *parent = nullptr);
    ~RectPainter();
};
#endif // RECTPAINTER_H
