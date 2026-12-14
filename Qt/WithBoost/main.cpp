#include <QApplication>
#include <QPushButton>
#include <QString>

#include <boost/algorithm/string.hpp>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    std::string message = "hello from boost";
    boost::to_upper(message);

    QPushButton button(QString::fromStdString(message));
    button.resize(300, 100);
    button.show();

    return app.exec();
}