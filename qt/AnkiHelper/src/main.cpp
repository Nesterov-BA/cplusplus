#include "mainwindow.h"
#include <math.h>

int main(int argc, char *argv[]) {
  QApplication a(argc, argv);
  MainWindow w;
  qDebug() << qApp->arguments();
  w.show();
  return QApplication::exec();
}
