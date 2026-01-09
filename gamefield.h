#pragma once
#include <QVector>
#include <random>
#include "cell.h"

class GameField {
public:
    GameField(int rows, int cols, int mines);

    void generateMines(int safe_r, int safe_c);
    void calculateNumbers();

    Cell& cell(int r, int c);

    int rows() const;
    int cols() const;
    int mines() const;
    QVector<QVector<Cell>>& get_field();

private:
    int pr_rows;
    int pr_cols;
    int pr_mines;

    QVector<QVector<Cell>> field;
    std::mt19937 rng;
};
