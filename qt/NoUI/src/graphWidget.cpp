#include "graphWidget.h"
#include <cmath>
#include <qboxlayout.h>
#include <qcolor.h>
#include <qlogging.h>
#include <qobject.h>
#include <qpaintdevice.h>
#include <qpen.h>
#include <qpoint.h>
#include <qtextedit.h>
#include <qtypes.h>
#include <vector>
#include <math.h>

graphWidget::graphWidget(QWidget *parent) : QWidget(parent) {
  setMinimumSize(100, 100);
  this->funcPoints = {};
}

graphWidget::~graphWidget() = default;

void graphWidget::setPoints(std::vector<double> x, std::vector<double> y) {
  if (x.size() != y.size()) {
    qCritical() << "X and Y arrays must be the same size.";
    return;
  }
  funcPoints = {};
  for (int i = 0; i < x.size(); i++) {
    funcPoints.push_back(QPointF(x[i], y[i]));
  }
  qDebug() << calculateBoundingBox(funcPoints);
  update();
}
void graphWidget::setPoints(std::vector<float> x, std::vector<float> y) {
  if (x.size() != y.size()) {
    qCritical() << "X and Y arrays must be the same size.";
    return;
  }
  for (int i = 0; i < x.size(); i++) {
    funcPoints.push_back(QPointF(x[i], y[i]));
  }
  update();
}

void graphWidget::paintEvent(QPaintEvent *) {
  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing, true);
  // Calculate the rectangle to be centered in the widget
  int x = (width() - 300) / 2;
  int y = (height() - 200) / 2;
  QPen *pen = new QPen;
  pen->setWidth(0);
  pen->setColor(QColor("red"));
  painter.setPen(*pen);
  painter.setBrush(QColor("red"));
  std::vector<QPointF> drawPoints;
  QRectF boundingBox = calculateBoundingBox(funcPoints);
  QTransform transform;
  transform.scale(
      400 / (boundingBox.bottomRight().x() - boundingBox.topLeft().x()),
      400 / (boundingBox.topLeft().y() - boundingBox.bottomRight().y()));
  // Translate the origin to map your x_min and y_min properly
  transform.translate(-boundingBox.topLeft().x(),
                      -boundingBox.bottomRight().y());

  // Apply the matrix to the painter
  painter.setWorldTransform(transform);
  painter.drawPolyline(funcPoints.data(), funcPoints.size());
}

QRectF graphWidget::calculateBoundingBox(std::vector<QPointF> points) {
  qreal minX = INFINITY;
  qreal minY = INFINITY;
  qreal maxX = -INFINITY;
  qreal maxY = -INFINITY;
  for (QPointF currentPosition : points) {
    qreal x = currentPosition.x();
    qreal y = currentPosition.y();

    if (currentPosition.x() < minX) {
      minX = currentPosition.x();
    }
    if (currentPosition.y() < minY) {
      minY = currentPosition.y();
    }
    if (currentPosition.x() > maxX) {
      maxX = currentPosition.x();
    }
    if (currentPosition.y() > maxY) {
      maxY = currentPosition.y();
    }
  }
  QRectF res = QRectF(QPointF(minX, maxY), QPointF(maxX, minY));
  return res;
}
