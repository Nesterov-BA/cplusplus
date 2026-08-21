#ifndef HIGHLIGHTER_H
#define HIGHLIGHTER_H

#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QTextEdit>
#include <QPushButton>
#include <qboxlayout.h>
#include <qtextedit.h>
#include <qwidget.h>
#include <string>
#include <vector>
#include "ankiconnect.hpp"
#include "mecab.h"

using json = nlohmann::json;
class WordsHighlighter : public QWidget {
  Q_OBJECT

public:
  explicit WordsHighlighter(QWidget *parent = nullptr);
  ~WordsHighlighter() override;

  void highlightWords();
  void refreshDatabase();
  void loadDatabase();

private:
  QLabel *highlightedText;
  QHBoxLayout *hbox;
  QTextEdit *input;

private:
  // json ankiWords;
  std::string highlight(std::string text, std::string color);
  std::vector<std::string> wordsFound;
  std::vector<int> intervals;
  std::vector<long int> foundIds;
  int getWordDifficulty(std::string word);
  std::vector<int> getWordIndex(std::string word);

  std::string highlightText(std::string text);
private slots:
  void onTextChanged();
};
#endif // RTKWIDGET_H
