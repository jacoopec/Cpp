#include "mainwindow.h"
#include "ovrBtn.h"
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
    circleWidget_ = new CircleWidget();

    HoverButton *ovrBtn = new HoverButton("Start");

    
    vlayout->addWidget(label2_);
    vlayout->addWidget(label_);
    vlayout->addWidget(button_);
    vlayout->addWidget(button2_);
    vlayout->addWidget(ovrBtn);
    vlayout->addWidget(circleWidget_);
    hlayout->addLayout(vlayout);
    
    setCentralWidget(central);
    
    setWindowTitle("Il mio primo progetto Qt");
    resize(360, 180);
    
    QObject::connect(ovrBtn, &HoverButton::hovered,
                    ovrBtn, [ovrBtn](bool inside) {

        if (inside)
            ovrBtn->setStyleSheet("background-color: red;");
            label2_->setText(QString("Ovver Button Hovered!"));
        else
            ovrBtn->setStyleSheet("background-color: blue;");
    });

    QObject::connect(ovrBtn, &SpecialButton::entered,
                    ovrBtn, [ovrBtn](bool inside) {
            label2_->setText(QString("Ovver Button entered  !"));
    });

    QObject::connect(ovrBtn, &SpecialButton::left,
                    ovrBtn, [ovrBtn](bool inside) {
            label2_->setText(QString("Ovver Button left  !"));
    });

    QObject::connect(ovrBtn, &SpecialButton::doubleClicked,
                    ovrBtn, [ovrBtn](bool inside) {
            label2_->setText(QString("Ovver Button double clicked  !"));
    });

    QObject::connect(ovrBtn, &SpecialButton::pressed,
                    ovrBtn, [ovrBtn](bool inside) {
            label2_->setText(QString("Ovver Button pressed  !"));
    });

    connect(button_, &QPushButton::clicked, this, [this]() {
        ++count_;
        label_->setText(QString("Conteggio: %1").arg(count_));
    });

    connect(button2_, &QPushButton::clicked, this, [this]() {
        --count_;
        label_->setText(QString("Conteggio: %1").arg(count_));
    });
}
