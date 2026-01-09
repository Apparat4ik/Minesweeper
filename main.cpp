#include "mainwindow.h"

#include <QApplication>

using namespace std;


int main(int argc, char *argv[]) {
    random_device rng;
    uniform_int_distribution<int> r_dist(6, 15);
    uniform_int_distribution<int> c_dist(6, 15);

    int ROWS = r_dist(rng);
    int COLS = r_dist(rng);

    uniform_int_distribution<int> mine_dist(ROWS * COLS / 10, ROWS * COLS / 4);
    int MINES = mine_dist(rng);


    QApplication a(argc, argv);
    MainWindow w(ROWS, COLS, MINES);
    w.show();
    return a.exec();
}
