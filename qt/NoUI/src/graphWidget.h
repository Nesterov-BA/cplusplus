#ifndef GRAPHWIDGET_H
#define GRAPHWIDGET_H

#include <QApplication>
#include <QWidget>
#include <QPainter>
#include <qboxlayout.h>
#include <qpaintdevice.h>
#include <qpoint.h>
#include <qtextedit.h>
#include <qwidget.h>
#include <vector>

class graphWidget : public QWidget {
  Q_OBJECT

public:
  explicit graphWidget(QWidget *parent = nullptr);
  ~graphWidget() override;
  void setPoints(std::vector<double> x, std::vector<double> y);
  void setPoints(std::vector<float> x, std::vector<float> y);

private:
  std::vector<QPointF> funcPoints;
  QRectF calculateBoundingBox(std::vector<QPointF> points);

protected:
  void paintEvent(QPaintEvent *) override;
};
#endif // MAINWINDOW_H
