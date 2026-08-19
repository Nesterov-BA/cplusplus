#include "mainwindow.h"
#include <qboxlayout.h>
#include <qdebug.h>
#include <qlogging.h>
#include <qobject.h>
#include <qslider.h>
#include <qtextedit.h>
#include <qwidget.h>

using json = nlohmann::json;
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {

  highlighter = new WordsHighlighter(this);
  central = new QWidget(this);
  btnQuit = new QPushButton("Тестовая кнопка");
  loadBase = new QPushButton("Load Database");
  highlightWords = new QPushButton("Highlight Words");
  vbox = new QVBoxLayout();
  vbox->addWidget(highlighter);
  vbox->addWidget(highlightWords);
  vbox->addWidget(btnQuit);
  vbox->addWidget(loadBase);
  central->setLayout(vbox);
  setCentralWidget(central);
  connect(btnQuit, SIGNAL(clicked()), SLOT(onButtonClicked()));
  connect(loadBase, SIGNAL(clicked()), SLOT(onLoadBaseClicked()));
  connect(highlightWords, SIGNAL(clicked()), SLOT(onHighlightClicked()));
}

MainWindow::~MainWindow() = default;
void MainWindow::onButtonClicked() { highlighter->refreshDatabase(); }
void MainWindow::onLoadBaseClicked() { highlighter->loadDatabase(); }
void MainWindow::onHighlightClicked() { highlighter->highlightWords(); }
