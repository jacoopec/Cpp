#include <QCoreApplication>
#include <QObject>
#include <QDebug>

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


int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);

    Sender sender;
    Receiver receiver;

    QObject::connect(
        &sender,
        &Sender::messageSent,
        &receiver,
        &Receiver::receiveMessage
    );

    sender.sendMessage();

    
    return app.exec();
}

#include "main.moc"