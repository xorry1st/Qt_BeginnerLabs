#include "mymainwindow.h"
#include <QApplication>
#include <QTranslator>
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QTranslator translator;
    translator.load(":/Translations/lab4_ru.qm");
    a.installTranslator(&translator);
    MyMainWindow w;
    w.show();

    return a.exec();
}
