#include "mainwindow.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Prima GUI Qt");
    resize(320, 180);

    label = new QLabel("Hai cliccato 0 volte", this);
    auto *button = new QPushButton("Clicca qui", this);
    auto *layout = new QVBoxLayout(this);

    layout->addWidget(label);
    layout->addWidget(button);

    connect(button, &QPushButton::clicked, this, [this]() {
        ++clicks;
        label->setText(QString("Hai cliccato %1 volte").arg(clicks));
    });
}
