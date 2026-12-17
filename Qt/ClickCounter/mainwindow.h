#pragma once

#include <QMainWindow>
#include "ovrBtn.h"

class CircleWidget : public QWidget {
public:
    using QWidget::QWidget;

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);

        painter.setRenderHint(QPainter::Antialiasing);
        painter.setBrush(Qt::blue);
        painter.setPen(Qt::NoPen);

        painter.drawEllipse(30, 30, 100, 100);
    }
};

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
    CircleWidget *circleWidget_ = nullptr;
    int count_ = 0;
};
