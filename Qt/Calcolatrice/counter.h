#pragma once

#include <QObject>

class Counter : public QObject {
    Q_OBJECT

public:
    explicit Counter(QObject *parent = nullptr)  : QObject(parent) {}

    void increment() {
        ++value;

        // Emit the custom signal
        emit valueChanged(value);
    }

signals:
    void valueChanged(int newValue);

private:
    int value = 0;
};