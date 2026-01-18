#include "CppEasyVideoEditUI.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    CppEasyVideoEditUI w;
    w.show();
    return a.exec();
}
