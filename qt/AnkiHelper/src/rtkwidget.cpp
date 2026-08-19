#include "rtkwidget.h"
#include <qboxlayout.h>
#include <qlabel.h>
#include <qwidget.h>
RtkWidget::RtkWidget(QWidget *parent) : QWidget(parent) {
  rtkStory = new QLabel("test");
  hbox = new QHBoxLayout();
  hbox->addWidget(rtkStory);
  setLayout(hbox);
}

RtkWidget::~RtkWidget() = default;
