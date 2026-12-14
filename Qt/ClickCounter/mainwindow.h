#pragma once

#include <QMainWindow>

class QLabel;
class QPushButton;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QLabel *label_ = nullptr;
    QLabel *label2_ = nullptr;
    QPushButton *button_ = nullptr;
    QPushButton *button2_ = nullptr;
    int count_ = 0;
};
