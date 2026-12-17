#include "worker.h"
#include <QThread>
#include <QDebug>

Worker::Worker(int interval, QObject* parent)
    : QObject(parent), interval(interval)
{
}

void Worker::start()
{
    if (!timer) {
        timer = new QTimer(this);

        connect(timer, &QTimer::timeout,
                this, &Worker::process);
    }

    timer->start(interval);
}

void Worker::stop()
{
    if (timer)
        timer->stop();
}

void Worker::process()
{
    counter++;

    qDebug() << "Running in thread:"
             << QThread::currentThreadId()
             << "Counter:" << counter;

    emit resultReady(counter);
}