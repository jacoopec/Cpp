#include <QtQuick>

int main(){
    QGuiApplication app(argc, argv); //application's instance
    QQuickView view;
    view.setSource(QUrl("main.qml"));
    view.show();
    return app.exec();
}