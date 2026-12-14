#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include "counter.h"

#include <QTimer>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;

    auto *layout = new QVBoxLayout(&window);
    auto *button = new QPushButton("Increment");
    auto *label = new QLabel("Counter: 0");

    Counter counter;

    layout->addWidget(button);
    layout->addWidget(label);

    // Built-in signal -> normal member function
    QObject::connect(
        button, &QPushButton::clicked,
        &counter, &Counter::increment
    );

    // Custom signal -> lambda
    QObject::connect(
        &counter, &Counter::valueChanged,
        label, [label](int value) {
            label->setText(
                QString("Counter: %1").arg(value)
            );
        }
    );

    QTimer timer;

    QObject::connect(
        &timer, &QTimer::timeout,
        &counter, &Counter::increment
    );

    timer.start(3000); // Ogni 3000 ms = 3 secondi

    window.show();

    return app.exec();
}