#pragma once

#include <QWidget>
#include <QThread>
#include <QLabel>
#include <QPushButton>
#include <array>

#include "worker.h"

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

signals:
    void startWorkers();
    void stopWorkers();

private:
    std::array<QThread*, 3> threads{};
    std::array<Worker*, 3> workers{};
    std::array<QLabel*, 3> labels{};

    QPushButton* startButton;
    QPushButton* stopButton;
};