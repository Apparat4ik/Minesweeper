#pragma once

#include <QMainWindow>
#include <QPushButton>
#include <QVector>

#include "gamefield.h"
#include "controller.h"


class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(int rows, int cols, int mines,
                        QWidget *parent = nullptr);

private:
    int ROWS;
    int COLS;
    int MINES;

    QVector<QVector<QPushButton*>> buttons;

    GameField field;
    GameController controller;

    void createUI();
    void handleLeftClick(int r, int c);
    void handleRightClick(int r, int c);
    void updateButton(int r, int c);
};
