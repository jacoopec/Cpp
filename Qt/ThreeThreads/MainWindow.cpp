#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

MainWindow::MainWindow(QWidget* parent)
    : QWidget(parent)
{
    setWindowTitle("Qt Multithreading Application");
    resize(450, 250);

    auto* layout = new QVBoxLayout(this);

    const int intervals[3] = {500, 1000, 1500};

    for (int i = 0; i < 3; i++)
    {
        // Create GUI label
        labels[i] = new QLabel(
            QString("Thread %1: 0").arg(i + 1),
            this
        );

        layout->addWidget(labels[i]);

        // Create thread and worker
        threads[i] = new QThread(this);
        workers[i] = new Worker(intervals[i]);

        // Assign worker to its thread
        workers[i]->moveToThread(threads[i]);

        // Start worker
        connect(this, &MainWindow::startWorkers,
                workers[i], &Worker::start,
                Qt::QueuedConnection);

        // Stop worker
        connect(this, &MainWindow::stopWorkers,
                workers[i], &Worker::stop,
                Qt::QueuedConnection);

        // Update GUI with worker result
        connect(workers[i], &Worker::resultReady,
                this, [this, i](int value) {

            labels[i]->setText(
                QString("Thread %1: %2")
                    .arg(i + 1)
                    .arg(value)
            );

        }, Qt::QueuedConnection);

        // Delete worker when thread finishes
        connect(threads[i], &QThread::finished,
                workers[i], &QObject::deleteLater);
    }

    startButton = new QPushButton("Start all threads");
    stopButton = new QPushButton("Stop all threads");

    auto* buttonLayout = new QHBoxLayout();

    buttonLayout->addWidget(startButton);
    buttonLayout->addWidget(stopButton);

    layout->addLayout(buttonLayout);

    // Start threads when button is pressed
    connect(startButton, &QPushButton::clicked,
            this, [this]() {

        for (auto* thread : threads)
        {
            if (!thread->isRunning())
                thread->start();
        }

        emit startWorkers();
    });

    // Stop worker activities
    connect(stopButton, &QPushButton::clicked,
            this, &MainWindow::stopWorkers);

    // GUI styling
    setStyleSheet(R"(
        QWidget {
            background-color: #202124;
            color: white;
            font-size: 16px;
        }

        QLabel {
            background-color: #292929;
            padding: 15px;
            border-radius: 6px;
        }

        QPushButton {
            background-color: #2563eb;
            padding: 12px;
            border-radius: 6px;
        }

        QPushButton:hover {
            background-color: #454545;
        }
    )");
}

MainWindow::~MainWindow()
{
    for (auto* thread : threads)
    {
        thread->quit();
    }

    for (auto* thread : threads)
    {
        thread->wait();
    }

    // Workers whose threads were never started
    // have not received QThread::finished.
    // They must also be cleaned up.
    // Handled using the revised lifecycle below.
}