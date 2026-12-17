#pragma once

#include <QObject>
#include <QTimer>

class Worker : public QObject
{
    Q_OBJECT

public:
    explicit Worker(int interval,
                    QObject* parent = nullptr);

public slots:
    void start();
    void stop();
    void process();

signals:
    void resultReady(int value);

private:
    QTimer* timer = nullptr;
    int interval;
    int counter = 0;
};