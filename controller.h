#pragma once
#include "gamefield.h"

enum class OpenResult {
    Opened,
    Mine,
    Ignored,
    End
};

class GameController {
public:
    GameController(GameField& field);

    OpenResult openCell(int r, int c);
    void toggleFlag(int r, int c);
    bool isWin() const;

    bool first_click = true;
    bool end_of_game = false;

private:
    void floodFill(int r, int c);

    GameField& field;
};
