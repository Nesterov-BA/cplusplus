#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QFileDialog>
#include <QMainWindow>
#include <cmath>
#include <math.h>
#include <qboxlayout.h>
#include <qcolor.h>
#include <qdir.h>
#include <qlabel.h>
#include <qlogging.h>
#include <qobject.h>
#include <qpaintdevice.h>
#include <qpen.h>
#include <qpoint.h>
#include <qpushbutton.h>
#include <qtextedit.h>
#include <qtypes.h>
#include <vector>

class MainWindow : public QMainWindow {
    Q_OBJECT

  public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

  private:
    QLabel *label;
    QPushButton *btnOpenFile;
    QVBoxLayout *vbox;
    QHBoxLayout *hbox;
    QWidget *central;
    QString filename = "";
    std::vector<char> filebytes;
  private slots:
    void onButtonClicked();
};
#endif // MAINWINDOW_H
