#include "mainwindow.h"
#include "rungeKutta.hpp"
#include <qboxlayout.h>
#include <qdebug.h>
#include <qlogging.h>
#include <qobject.h>
#include <qslider.h>
#include <qtextedit.h>
#include <vector>

double alpha;
double dx(double x, double y) {
  x = x;
  return y;
}
inline double dy(double x, double y) {
  return /*alpha*/ alpha * (1 - x * x) * y - x;
}
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {

  central = new QWidget(this);
  textWidget = new QWidget(central);
  label = new QLabel("Привет, мир!");
  textField = new QTextEdit();
  label->setAlignment(Qt::AlignCenter);
  btnQuit = new QPushButton("&Закрыть окно");
  slider = new QSlider(Qt::Horizontal);
  vbox = new QVBoxLayout();
  hbox = new QHBoxLayout();
  hbox->addWidget(label);
  paintWidget = new graphWidget();

  hbox->addWidget(textField);
  vbox->addWidget(paintWidget);
  textWidget->setLayout(hbox);

  vbox->addWidget(btnQuit);
  vbox->addWidget(slider);
  central->setLayout(vbox);
  setCentralWidget(central);
  connect(btnQuit, SIGNAL(clicked()), SLOT(onButtonClicked()));
  connect(slider, &QSlider::valueChanged, this, &MainWindow::onSliderMoved);
}

MainWindow::~MainWindow() = default;
void MainWindow::onButtonClicked() {
  QString string = textField->toPlainText();
  qDebug() << string;
  label->setText(string);
}

void MainWindow::onSliderMoved(int value) {
  vector<float> emptyVector = {};
  paintWidget->setPoints(emptyVector, emptyVector);
  qDebug() << value << (float)value / 10;
  alpha = (float)value / 10;

  double xStart = 2;
  double yStart = 0;
  double xEnd, yEnd;
  double cycleL, cycleR;
  vector<vector<double>> xyVec =
      findCycle(xStart, yStart, dx, dy, &xEnd, &yEnd);
  qDebug() << xyVec[0].size();
  paintWidget->setPoints(xyVec[0], xyVec[1]);
  paintWidget->update();
}
