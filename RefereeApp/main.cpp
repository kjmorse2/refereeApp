#include "view/mainwindow.h"
#include "model/course.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Course course(":/course.json");
    MainWindow w;
    w.show();
    return QCoreApplication::exec();
}
