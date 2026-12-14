#include <QApplication>
#include <QPushButton>
#include <QThread>
#include <QObject>
#include <QDebug>

class Worker : public QObject {
    Q_OBJECT

public slots:
    void process() {
        qDebug() << "Worker started!";
        qDebug() << "Worker ID:" << QThread::currentThreadId();

        QThread::sleep(3);

        qDebug() << "Worker finished!";
        emit finished();
    }

signals:
    void finished();
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QPushButton button("Main thread");
    QThread thread;
    Worker* worker = new Worker();

    worker->moveToThread(&thread);

    QObject::connect(
        &thread, &QThread::started,
        worker, &Worker::process
    );

    QObject::connect(
        worker, &Worker::finished,
        &thread, &QThread::quit
    );

    QObject::connect(
        &thread, &QThread::finished,
        worker, &QObject::deleteLater
    );

    qDebug() << "Main ID:" << QThread::currentThreadId();

    thread.start();

    button.show();

    int result = app.exec();

    thread.quit();
    thread.wait();

    return result;
}

#include "main.moc"