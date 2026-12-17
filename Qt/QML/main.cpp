#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    engine.loadFromModule("QMLExample", "Main");

    if (engine.rootObjects().isEmpty())
        qDebug() << "Error loading QML file";

    return app.exec();
}