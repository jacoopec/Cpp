#include <QApplication>
#include <QPushButton>  
#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include "counter.h"

void handleClick() {
    qDebug() << "Button clicked!";
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QWidget window;
    window.setWindowTitle("Signal & Slot Example");

    auto* layout = new QVBoxLayout(&window);
    auto* label = new QLabel("Hello");
    auto*button = new QPushButton("Click me");
    auto *label2 = new QLabel("Counter: 0");

    Counter counter;

    layout->addWidget(label);
    layout->addWidget(button);
    layout->addWidget(label2);

    QObject::connect(button, &QPushButton::clicked, &handleClick);
    QObject::connect(button, &QPushButton::clicked,&counter, &Counter::increment);
    QObject::connect(&counter, &Counter::valueChanged, label2, [label2](int value) {
            label2->setText(QString("Counter: %1").arg(value));});

    window.show();

    return app.exec();
}