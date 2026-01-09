#pragma once

struct Cell {
    bool mine = false;
    bool open = false;
    bool flag = false;
    int around = 0;
};
