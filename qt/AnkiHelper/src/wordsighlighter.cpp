#include "wordsighlighter.h"
#include <iostream>
#include <qboxlayout.h>
#include <qdebug.h>
#include <qlabel.h>
#include <qtextedit.h>
#include <string>
#include <vector>
#include <QProgressDialog>
#include <QShortcut>
#include <QKeySequence>
#include "vectorHelpers.hpp"

WordsHighlighter::WordsHighlighter(QWidget *parent) : QWidget(parent) {
  foundIds = {};
  wordsFound = {};
  intervals = {};

  highlightedText = new QLabel("Highlighted text will be here.");
  input = new QTextEdit();

  QFont font = input->font();
  font.setPointSize(30); // or font.setPixelSize(18);
  input->setFont(font);
  hbox = new QHBoxLayout();

  QFont font2 = highlightedText->font();
  font2.setPointSize(30); // or font.setPixelSize(18);
  highlightedText->setFont(font2);
  highlightedText->setWordWrap(true);

  hbox->addWidget(input);
  hbox->addWidget(highlightedText);
  setLayout(hbox);
  // connect(input, SIGNAL(textChanged()), SLOT(onTextChanged()));
  QShortcut *shortcut = new QShortcut(QKeySequence(tr("Shift+Return")), input);
  connect(shortcut, SIGNAL(activated()), SLOT(onTextChanged()));
  std::cout << "Finished creating stuff\n";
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
  QProgressDialog progress("Processing anki cards", "Abort", 0, idVec.size(),
                           this);
  progress.setWindowModality(Qt::WindowModal);

  for (size_t i = 0; i < idVec.size(); i += BATCH) {
    json batchIds = json::array();

    size_t end = std::min(i + BATCH, idVec.size());
    for (size_t j = i; j < end; ++j) {

      progress.setValue(j);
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

  progress.setValue(idVec.size());
  std::cout << "Processed all cards\n";

  std::ofstream outputFile("cardInfo.json");
  outputFile << allCards[0];

  std::ofstream database("database.csv");
  wordsFound.clear();
  for (auto &card : allCards) {
    std::string word = card["fields"]["Word"]["value"];
    std::cout << word << '\n';
    database << card["cardId"] << "," << word << "," << card["interval"]
             << '\n';
  }
  std::cout << "Finished loading\n";
  loadDatabase();
}

void WordsHighlighter::highlightWords() {
  QString string = input->toPlainText();
  qDebug() << string;
  std::string text = string.toStdString();
  std::string result = highlightText(text);
  highlightedText->setText(QString::fromUtf8(result));
}

std::string WordsHighlighter::highlight(std::string text, std::string color) {
  std::string result = "";

  result += "<span style=\"text-decoration: underline; "
            "text-decoration-color: ";
  result += color;
  result += ";text-decoration-thickness: 50px;\">";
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
  foundIds = {};
  wordsFound = {};
  intervals = {};
  while (std::getline(fin, line)) {
    elements = split(line, ',');
    currId = std::stol(elements[0]);
    currWord = elements[1];
    if (elements.size() > 2) {
      currInterval = std::stoi(elements[2]);
    } else {
      currInterval = 0;
      std::cout << elements << '\n';
    }
    foundIds.push_back(currId);
    wordsFound.push_back(currWord);
    intervals.push_back(currInterval);
  }
  std::cout << "Loaded " << intervals.size() << " words from database.\n";
}
std::vector<int> WordsHighlighter::getWordIndex(std::string word) {
  std::vector<int> index = {-1};
  for (int i = 0; i < wordsFound.size(); i++) {
    if (wordsFound[i] == word) {
      if (index[0] == -1) {
        index[0] = i;
      } else {
        index.push_back(i);
      }
    }
  }
  return index;
}
int WordsHighlighter::getWordDifficulty(std::string word) {
  std::vector<int> index = getWordIndex(word);
  if (index[0] == -1) {
    return 4;
  }
  std::vector<int> wordIntervals = {};
  float meanInterval;
  for (int id : index) {
    wordIntervals.push_back(intervals[id]);
  }
  meanInterval = mean(wordIntervals);
  if (meanInterval < 0.000001) {
    return 3;
  } else if (meanInterval < 30) {
    return 2;
  } else {
    return 1;
  }
}
std::string WordsHighlighter::highlightText(std::string text) {
  std::vector<std::string> regularPartsofSpeech = {
      "名詞", "動詞", "連体詞", "副詞", "形容詞", "形容動詞語幹", "感動詞"};
  int difficulty;
  std::string partOfSpeech;
  MeCab::Tagger *tagger = MeCab::createTagger("");
  std::string result = "<html><body>"; // Start with HTML wrapper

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
    partOfSpeech = split(feature, ',')[0];
    difficulty = getWordDifficulty(word);
    // std::cout << word << " -> " << difficulty
    // << " isin: " << isIn(word, wordsFound) << "\n";
    // std::cout << surface << ", " << split(feature, ',') << "\n";
    if (difficulty == 3) {
      result += highlight(surface, "#FF8F00");

    } else if (difficulty == 1) {

      result += highlight(surface, "#28c628");
    } else if (difficulty == 2) {

      result += highlight(surface, "#c6c628");

    } else if (isIn(partOfSpeech, regularPartsofSpeech) && word != "*") {
      result += highlight(surface, "#C62828");
    } else {
      result += surface;
    }
    result += "&nbsp;";
  }
  result += "</body></html>";

  return result;
}

void WordsHighlighter::onTextChanged() {
  QTextCursor cursor = input->textCursor();
  int cursorPosition = cursor.position();
  input->blockSignals(true);
  QString string = input->toPlainText();
  qDebug() << string;
  qDebug() << cursorPosition;
  std::string text = string.toStdString();
  std::string result = highlightText(text);
  input->setText(QString::fromUtf8(result));
  input->blockSignals(false);
  cursor.setPosition(cursorPosition);
  input->setTextCursor(cursor);
}
