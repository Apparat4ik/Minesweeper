#include "gamefield.h"

using namespace std;

GameField::GameField(int init_rows, int init_cols, int init_mines)
    : pr_rows(init_rows), pr_cols(init_cols), pr_mines(init_mines)
    , field(init_rows, QVector<Cell>(init_cols))
    , rng(random_device{}()) {}

void GameField::generateMines(int safe_r, int safe_c) {
    uniform_int_distribution<int> r_dist(0, pr_rows - 1);
    uniform_int_distribution<int> c_dist(0, pr_cols - 1);

    int placed = 0;
    while (placed < pr_mines) {
        int r = r_dist(rng);
        int c = c_dist(rng);

        if (!field[r][c].mine && !(r == safe_r && c == safe_c)) {
            field[r][c].mine = true;
            placed++;
        }
    }
}

QVector<QVector<Cell>>& GameField::get_field() {
    return field;
}

void GameField::calculateNumbers() {
    for (int r = 0; r < pr_rows; r++)
        for (int c = 0; c < pr_cols; c++)
            for (int dr = -1; dr <= 1; dr++)
                for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0)
                        continue;
                    int nr = r + dr;
                    int nc = c + dc;
                    if (nr >= 0 && nr < pr_rows &&
                        nc >= 0 && nc < pr_cols &&
                        field[nr][nc].mine)
                        field[r][c].around++;
                }
}

Cell& GameField::cell(int r, int c) {
    return field[r][c];
}

int GameField::rows() const {return pr_rows;}
int GameField::cols() const {return pr_cols;}
int GameField::mines() const {return pr_mines;}
