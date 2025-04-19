#include "mainwindow.h"
#include <QApplication>
#include "obe.h"


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    //fixing the size of the window
    w.setFixedHeight(480);
    w.setFixedWidth(800);
    //setting the title of the window
    w.setWindowTitle("OBE SYSTEM");
    w.show();
    return a.exec();
}



