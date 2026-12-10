#include "sigslot.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    SigSlot w;
    w.show();

    return a.exec();
}
