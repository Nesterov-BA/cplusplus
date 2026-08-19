#include "wordsighlighter.h"
#include <iostream>
#include <qboxlayout.h>
#include <qlabel.h>
#include <qtextedit.h>
#include <vector>
#include "vectorHelpers.hpp"

WordsHighlighter::WordsHighlighter(QWidget *parent) : QWidget(parent) {
  wordsFound = {};
  intervals = {};

  highlightedText = new QLabel("Highlighted text will be here.");
  input = new QTextEdit();
  hbox = new QHBoxLayout();

  QFont font = highlightedText->font();
  font.setPointSize(30); // or font.setPixelSize(18);
  highlightedText->setFont(font);
  highlightedText->setWordWrap(true);

  hbox->addWidget(input);
  hbox->addWidget(highlightedText);
  setLayout(hbox);
  loadDatabase();
  // refreshDatabase();
}
WordsHighlighter::~WordsHighlighter() = default;

void WordsHighlighter::refreshDatabase() {
  AnkiClient anki;
  json idParams, cardParams;
  idParams["query"] = "deck:\"Mining\"";
  auto ids = anki.request("findCards", idParams)["result"];

  std::vector<long int> idVec;
  for (auto &id : ids)
    idVec.push_back(id);
  std::cout << "Total ids: " << idVec.size() << std::endl;
  const size_t BATCH = 100;
  json allCards = json::array();
  for (size_t i = 0; i < idVec.size(); i += BATCH) {
    json batchIds = json::array();
    size_t end = std::min(i + BATCH, idVec.size());
    for (size_t j = i; j < end; ++j) {
      batchIds.push_back(idVec[j]);
    }
    cardParams["cards"] = batchIds;
    // std::cout << batchIds << '\n';
    auto res = anki.request("cardsInfo", cardParams)["result"];
    for (auto &card : res) {
      allCards.push_back(card);
    }
    std::cout << "Processed " << i << "cards\n";
  }

  std::cout << "Processed all cards\n";

  std::ofstream outputFile("cardInfo.json");
  outputFile << allCards[0];

  std::ofstream database("database.csv");
  wordsFound.clear();
  for (auto &card : allCards) {
    std::string word = card["fields"]["Word"]["value"];
    database << card["cardId"] << "," << word << "," << card["interval"]
             << '\n';
    wordsFound.push_back(word);
    intervals.push_back(card["interval"]);
  }

  std::cout << wordsFound << '\n' << intervals << '\n';
}

void WordsHighlighter::highlightWords() {
  std::cout << "pressed highlight";

  MeCab::Tagger *tagger = MeCab::createTagger("");
  std::string result = "<html><body>"; // Start with HTML wrapper

  QString string = input->toPlainText();
  qDebug() << string;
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
void WordsHighlighter::loadDatabase() {
  std::fstream fin;
  fin.open("database.csv", std::ios::in);
  std::string line;
  std::vector<std::string> elements;
  long int currId;
  int currInterval;
  std::string currWord;
  foundIds.clear();
  wordsFound.clear();
  intervals.clear();
  while (std::getline(fin, line)) {
    elements = split(line, ',');
    currId = std::stol(elements[0]);
    currWord = elements[1];
    currInterval = std::stoi(elements[2]);
    foundIds.push_back(currId);
    wordsFound.push_back(currWord);
    intervals.push_back(currInterval);
  }
}
