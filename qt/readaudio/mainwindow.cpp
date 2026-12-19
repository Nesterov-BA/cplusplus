#include "mainwindow.h"
#include "src/mpfilefunc.h"
#include "src/readbytes.h"
#include <iostream>
#include <qlabel.h>
#include <qpushbutton.h>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    central = new QWidget(this);
    label = new QLabel("");
    btnOpenFile = new QPushButton("Открыть файл");

    vbox = new QVBoxLayout();
    hbox = new QHBoxLayout();

    hbox->addWidget(label);
    vbox->addLayout(hbox);
    vbox->addWidget(btnOpenFile);

    central->setLayout(vbox);
    setCentralWidget(central);

    connect(btnOpenFile, &QPushButton::clicked, this,
            &MainWindow::onButtonClicked);
}

MainWindow::~MainWindow() = default;

void MainWindow::onButtonClicked() {
    filename =
        QFileDialog::getOpenFileName(this, tr("Открыть файл"), QDir::homePath(),
                                     tr("Аудио (*.mp3);;Все файлы (*.*)"));
    label->setText(filename);
    filebytes = read_bytes(filename.toStdString());
    std::string content(filebytes.begin(), filebytes.end());
    std::cout << tag_size(filebytes) << std::endl;
    print_version(filebytes);
    metadata(filebytes);
    print_audio_header(filebytes);
    // std::cout << content << '\n';
}
