#pragma once

#include <QWidget>

class QLabel;

class MainWindow : public QWidget {
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QLabel *label;
    int clicks = 0;
};