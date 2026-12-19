#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QTextEdit>
#include <QSlider>
#include <QPainter>
#include <qboxlayout.h>
#include <qtextedit.h>
#include <qwidget.h>

#include "graphWidget.h"
#include <string>
#include <vector>

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow() override;

private:
  QLabel *label;
  QPushButton *btnQuit;
  QVBoxLayout *vbox;
  QHBoxLayout *hbox;
  QWidget *central;
  QWidget *textWidget;
  QTextEdit *textField;
  graphWidget *paintWidget;
  QSlider *slider;
  float _alpha;
  std::vector<char> filebytes;
private slots:
  void onButtonClicked();
  void onSliderMoved(int value);
};
#endif // MAINWINDOW_H
