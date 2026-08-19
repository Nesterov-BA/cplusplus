#ifndef RTKWIDGET_H
#define RTKWIDGET_H

#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QTextEdit>
#include <qboxlayout.h>
#include <qtextedit.h>
#include <qwidget.h>
#include <unordered_map>

class RtkWidget : public QWidget {
  Q_OBJECT

public:
  explicit RtkWidget(QWidget *parent = nullptr);
  ~RtkWidget() override;

private:
  QLabel *rtkStory;
  QHBoxLayout *hbox;
  QTextEdit *kanjiInput;
  void setStory();

private:
  std::unordered_map<std::string, std::string> kanjiDict;
};
#endif // RTKWIDGET_H
