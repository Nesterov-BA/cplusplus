#include "wordsighlighter.h"
#include <qboxlayout.h>
#include <qlabel.h>
#include <qtextedit.h>
#include "vectorHelpers.hpp"

WordsHighlighter::WordsHighlighter(QWidget *parent) : QWidget(parent) {
  wordsFound = {};

  highlightedText = new QLabel("Highlighted text will be here.");
  input = new QTextEdit();
  hbox = new QHBoxLayout();

  QFont font = highlightedText->font();
  font.setPointSize(30); // or font.setPixelSize(18);
  highlightedText->setFont(font);

  hbox->addWidget(input);
  hbox->addWidget(highlightedText);
  setLayout(hbox);
  refreshDatabase();
}
WordsHighlighter::~WordsHighlighter() = default;

void WordsHighlighter::refreshDatabase() {
  AnkiClient anki;
  json idParams, cardParams;
  idParams["query"] = "deck:\"Mining\"";
  auto ids = anki.request("findCards", idParams)["result"];
  int idSize = 0;
  for (auto id : ids) {
    idSize += 1;
  }
  std::cout << idSize;
  cardParams["cards"] = ids;
  std::ofstream outputFile("cardInfo.json");
  auto res = anki.request("cardsInfo", cardParams)["result"];
  std::cout << res << '\n';
  std::vector<std::string> wordsFound = {};
  outputFile << res[0];
  for (auto card : res) {
    wordsFound.push_back(card["fields"]["Word"]["value"]);
    std::cout << card["fields"]["Word"]["value"] << ", ";
    std::cout << card["interval"] << "\n";
  }
}

void WordsHighlighter::highlightWords() {

  MeCab::Tagger *tagger = MeCab::createTagger("");
  std::string result = "<html><body>"; // Start with HTML wrapper

  QString string = input->toPlainText();
  std::string text = string.toStdString();

  const MeCab::Node *node = tagger->parseToNode(text.c_str());
  if (!node) {
    std::cerr << "Ошибка разбора: " << tagger->what() << std::endl;
  }

  for (; node; node = node->next) {
    if (node->stat == MECAB_BOS_NODE || node->stat == MECAB_EOS_NODE)
      continue;

    std::string surface(node->surface, node->length);
    std::string feature(node->feature);

    std::string word = "";
    if (split(feature, ',').size() > 6)
      word = split(feature, ',')[6];
    if (isIn(word, wordsFound)) {
      result += highlight(surface, "#FF8F00");

    } else {

      result += highlight(surface, "#C62828");
    }
    result += "&nbsp;";
  }
  result += "</body></html>";

  highlightedText->setText(QString::fromUtf8(result));
}
std::string WordsHighlighter::highlight(std::string text, std::string color) {
  std::string result = "";

  result += "<span style=\"text-decoration: underline; "
            "text-decoration-color: ";
  result += color;
  result += ";\">";
  result += text;
  result += "</span>";

  return result;
}
