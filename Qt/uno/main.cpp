#include  <QCoreApplication>
#include <QDebug>
#include <QString>
#include <iostream>
#include <limits>

int main(int argc, char* argv[]){
    QCoreApplication  app(argc, argv);
    QString msg = "Hello";
    qDebug() << msg;
    std::cout << "Press Enter to exit...";
    std::cin.get();
    return 0;
}