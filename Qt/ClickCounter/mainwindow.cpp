#include "mainwindow.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    auto *central = new QWidget(this);
    auto *vlayout = new QVBoxLayout();
    auto *hlayout = new QHBoxLayout(central);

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

    
    label2_  = new QLabel("el contador amariscos");
    label_   = new QLabel("Conteggio: 0");
    button_  = new QPushButton("Incrementa");
    button2_ = new QPushButton("Decrementa");
    button_->setStyleSheet("background-color: lightblue; font-size: 16px; padding: 10px;");
    button_->setCursor(Qt::PointingHandCursor);
    button_->setToolTip("Clicca per incrementare il conteggio");
    button2_->setStyleSheet("background-color: lightcoral; font-size: 16px; padding: 10px;");
    button2_->setCursor(Qt::PointingHandCursor);
    button2_->setToolTip("Clicca per decrementare il conteggio");

    vlayout->addWidget(label2_);
    vlayout->addWidget(label_);
    vlayout->addWidget(button_);
    vlayout->addWidget(button2_);

    hlayout->addLayout(vlayout);

    setCentralWidget(central);

    setWindowTitle("Il mio primo progetto Qt");
    resize(360, 180);

    connect(button_, &QPushButton::clicked, this, [this]() {
        ++count_;
        label_->setText(QString("Conteggio: %1").arg(count_));
    });

    connect(button2_, &QPushButton::clicked, this, [this]() {
        --count_;
        label_->setText(QString("Conteggio: %1").arg(count_));
    });
}
