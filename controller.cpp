#include "controller.h"

GameController::GameController(GameField& init_field)
    : field(init_field) {}

OpenResult GameController::openCell(int r, int c) {
    if (first_click) {
        field.generateMines(r, c);
        field.calculateNumbers();
        first_click = false;
    }

    if (!end_of_game) {
        Cell &cell = field.cell(r, c);

        if (cell.open || cell.flag)
            return OpenResult::Ignored;

        cell.open = true;

        if (cell.mine)
            return OpenResult::Mine;

        if (cell.around == 0) {
            floodFill(r, c);
        }

        return OpenResult::Opened;
    }
    return OpenResult::End;
}


void GameController::floodFill(int r, int c) {
    for (int dr = -1; dr <= 1; dr++)
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0)
                continue;

            int nr = r + dr;
            int nc = c + dc;

            if (nr < 0 || nr >= field.rows() ||
                nc < 0 || nc >= field.cols())
                continue;

            Cell &n = field.cell(nr, nc);

            if (n.open || n.flag || n.mine)
                continue;

            n.open = true;

            if (n.around == 0)
                floodFill(nr, nc);
        }
}

void GameController::toggleFlag(int r, int c) {
    Cell& cell = field.cell(r, c);
    if (!cell.open)
        cell.flag = !cell.flag;
}

bool GameController::isWin() const {
    int opened = 0;
    for (int r = 0; r < field.rows(); r++)
        for (int c = 0; c < field.cols(); c++)
            if (field.cell(r,c).open)
                opened++;

    return opened == field.rows() * field.cols() - field.mines();
}
