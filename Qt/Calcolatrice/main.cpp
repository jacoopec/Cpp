#include <QApplication>
#include <QObject>
#include <QDebug>
#include <QTimer>
#include <QLabel>
#include <QThread>
#include <QPushButton>
#include <QWidget>
#include <QVBoxLayout>
#include <QFile>
#include <opencv2/opencv.hpp>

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

class Sender : public QObject {
    Q_OBJECT
    public:
        void sendMessage() {
            emit messageSent("Hello from Sender!");
        }
    signals:
        void messageSent(const QString& message);
};


class Receiver : public QObject {
    Q_OBJECT
    public slots:
        void receiveMessage(const QString& message) {
            qDebug() << "Received:" << message;
        }
};


class Worker : public QObject {
    Q_OBJECT

    public slots:
        void process() {
            qDebug() << "Worker started!";
            std::cout << "Worker started!";
            std::cout << "Worker ID:" << QThread::currentThreadId();

            QThread::sleep(3);

            std::cout << "Worker finished!";
            emit finished();
        }

    signals:
        void finished();
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QFile file("../style.qss");

    if (file.open(QFile::ReadOnly | QFile::Text)) {
        app.setStyleSheet(QString::fromUtf8(file.readAll()));
        file.close();
    } else {
        qDebug() << "Unable to load stylesheet";
    }
    QWidget window;
    window.setObjectName("window");
    QHBoxLayout *hlayout = new QHBoxLayout(&window);
    QVBoxLayout *vlayout = new QVBoxLayout();
    QPushButton *button = new QPushButton("Increment");
    QPushButton *button2 = new QPushButton("sendMessage");
    QPushButton *button3 = new QPushButton("sendMessage");
    QPushButton *btnThread = new QPushButton("NewThread");
    button->setObjectName("button");
    button2->setObjectName("button");
    button3->setObjectName("button");
    btnThread->setObjectName("button");

    QLabel *label = new QLabel("0");
    QLabel *label2 = new QLabel("0");
    QLabel *label3 = new QLabel("0");
    QLabel *label4 = new QLabel("0");
    hlayout->addLayout(vlayout);
    
    vlayout->addWidget(button);
    vlayout->addWidget(button2);
    vlayout->addWidget(button3);
    vlayout->addWidget(label);
    vlayout->addWidget(label2);
    vlayout->addWidget(label3);
    vlayout->addWidget(label4);
    vlayout->addWidget(btnThread);
    Sender sender;
    Receiver receiver;
    QTimer timer;
    Counter counter;
    QLabel* labeli = new QLabel();
    QPixmap image("./img.bmp");
    

    if (image.isNull()) {
        qDebug() << "Failed to load image";
        return 1;
    }
    labeli->setFixedSize(image.size()/2);
    labeli->setPixmap(image);

    hlayout->addWidget(labeli);
    labeli->setScaledContents(true);
    labeli->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    labeli->setAlignment(Qt::AlignCenter);
    labeli->setStyleSheet("border: 1px solid black;");
    labeli->setContentsMargins(0, 0, 0, 0);
    labeli->setMargin(0);
    labeli->setIndent(0);


    QThread thread;
    Worker* worker = new Worker();

    // Assign the worker to the new thread
    worker->moveToThread(&thread);

    QObject::connect(
        btnThread, &QPushButton::clicked,
        &thread, [&]() {
            btnThread->setEnabled(false);
            thread.start();
        }
    );

    QObject::connect(
        &thread, &QThread::finished,
        btnThread, [btnThread]() {
            btnThread->setEnabled(true);
        }
    );

    QObject::connect(
        &thread, &QThread::started,
        worker, &Worker::process
    );

    QObject::connect(
        &sender,   &Sender::messageSent,
        &receiver, &Receiver::receiveMessage
    );

    QObject::connect(
        button2, &QPushButton::clicked,
        &receiver, [&receiver]() {receiver.receiveMessage("Hello!");}
    );

    QObject::connect(
        button3,
        &QPushButton::clicked,
        &sender,
        &Sender::sendMessage
    );
    

    QObject::connect(
        button, &QPushButton::clicked,
        &counter, &Counter::increment
    );

    QObject::connect(
        &timer, &QTimer::timeout,
        &sender, &Sender::sendMessage
    );

    QObject::connect(
        &counter, 
        &Counter::valueChanged,
        label, 
        [label](int value) {
            label->setText(
                QString("Counter: %1").arg(value)
            );
        }
    );
    QObject::connect(
        &counter, &Counter::valueChanged,
        label2, 
        [label2](int value) {
            label2->setText(
                QString("Counter: %1").arg(value)
            );
        }
    );

    QObject::connect(
        &counter, &Counter::valueChanged,
        label3, 
        [label3](int value) {
            label3->setText(
                QString("Counter: %1").arg(value)
            );
        }
    );

    QObject::connect(
        &counter, &Counter::valueChanged,
        label4, 
        [label4](int value) {
            label4->setText(
                QString("Counter: %1").arg(value)
            );
        }
    );


    QObject::connect(
        worker, &Worker::finished,
        btnThread, [btnThread]() {
            btnThread->setText("Processing completed");
        }
    );

    // Clean up the worker
    QObject::connect(
        &thread, &QThread::finished,
        worker, &QObject::deleteLater
    );
    
    thread.start();
    timer.start(3000);
    std::cout << "Main thread:" << QThread::currentThreadId();
    sender.sendMessage();
    
    window.show();
    int result = app.exec();
    thread.quit();
    thread.wait();
    return result;
}

// 

#include "main.moc"