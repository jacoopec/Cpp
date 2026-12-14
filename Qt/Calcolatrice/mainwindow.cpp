#include "mainwindow.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    auto *central = new QWidget(this);
    auto *vlayout = new QVBoxLayout(central);

    auto *gridUp   = new QGridLayout();
    auto *gridDown = new QGridLayout();

    central->setStyleSheet(R"(
        QWidget {
            background-color: #252525;
            color: white;
            font-family: Arial;
            font-size: 14px;
        }

        QPushButton {
            background-color: #0078D7;
            color: white;
            border: none;
            border-radius: 8px;
            padding: 10px;
        }

        QPushButton:hover {
            background-color: #005A9E;
        }

        QPushButton:pressed {
            background-color: #003F70;
        }
    )");


    button_ = new QPushButton("1");
    label_ = new QLabel("1");

    button2_ = new QPushButton("2");
    label2_ = new QLabel("2");

    button3_ = new QPushButton("3");
    label3_ = new QLabel("3");

    button4_ = new QPushButton("4");
    label4_ = new QLabel("4");

    gridUp->addWidget(button_, 1, 0);
    gridDown->addWidget(label_, 1, 0);

    gridUp->addWidget(button2_, 1, 1);
    gridDown->addWidget(label2_, 1, 1);

    gridUp->addWidget(button3_, 1, 2);
    gridDown->addWidget(label3_, 1, 2   );

    gridUp->addWidget(button4_, 1, 3);
    gridDown->addWidget(label4_, 1, 3);

    vlayout->addLayout(gridUp);
    vlayout->addLayout(gridDown);

    setCentralWidget(central);

    setWindowTitle("Il mio primo progetto Qt");
    resize(360, 180);

    connect(button_, &QPushButton::clicked, this, [this]() {
        ++count_;
        label_->setText(count_);
    });

    connect(button2_, &QPushButton::, this, [this]() {
        --count_;
        label_->setText(count_);
    });
}
