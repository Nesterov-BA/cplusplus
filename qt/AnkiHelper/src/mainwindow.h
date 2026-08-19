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

#include "wordsighlighter.h"

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow() override;

private:
  QPushButton *btnQuit;
  QPushButton *loadBase;
  QPushButton *highlightWords;

  QVBoxLayout *vbox;
  WordsHighlighter *highlighter;
  QWidget *central;
private slots:
  void onButtonClicked();
  void onLoadBaseClicked();
  void onHighlightClicked();
};
#endif // MAINWINDOW_H
