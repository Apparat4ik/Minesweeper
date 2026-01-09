#include "mainwindow.h"

#include <QGridLayout>
#include <QMessageBox>
#include <sstream>

using namespace std;

MainWindow::MainWindow(int rows, int cols, int mines, QWidget *parent)
    : QMainWindow(parent)
    , field(rows, cols, mines)
    , controller(field)
    , ROWS(rows), COLS(cols), MINES(mines) {

    buttons.resize(rows, QVector<QPushButton*>(cols, nullptr));
    createUI();
}

void MainWindow::createUI() {
    QWidget *central = new QWidget(this);
    QGridLayout *grid = new QGridLayout(central);

    for (int r = 0; r < field.rows(); ++r) {
        for (int c = 0; c < field.cols(); ++c) {
            QPushButton *btn = new QPushButton;
            btn -> setFixedSize(37, 37);

            grid -> addWidget(btn, r, c);
            buttons[r][c] = btn;

            // ЛКМ
            connect(btn, &QPushButton::clicked, this,
                    [=]() { handleLeftClick(r, c); });

            // ПКМ
            btn -> setContextMenuPolicy(Qt::CustomContextMenu);
            connect(btn, &QPushButton::customContextMenuRequested, this,
                    [=]() { handleRightClick(r, c); });
        }
    }

    setCentralWidget(central);
}

void MainWindow::handleLeftClick(int r, int c) {
    auto result = controller.openCell(r, c);

    if (result == OpenResult::End) return;
    stringstream message;

    QPushButton *btn;
    if (result == OpenResult::Mine) {
        int mine_count = 0;
        for (int i = 0; i < field.rows(); ++i) {
            for (int j = 0; j < field.cols(); ++j) {
                if (field.get_field()[i][j].mine) {
                    btn = buttons[i][j];
                    btn -> setText("💣");
                }
                if (field.get_field()[i][j].mine && field.get_field()[i][j].flag) {
                    mine_count++;
                }
                controller.end_of_game = true;
            }
        }

        message << "Вы подорвались на мине!" << endl
                << "Вы нашли мин: " << to_string(mine_count)
                << " из " << to_string(MINES);
        QMessageBox::critical(this, "Поражение",
                              QString::fromStdString(message.str()));
        return;
    }

    for (int i = 0; i < field.rows(); i++)
        for (int j = 0; j < field.cols(); j++)
            updateButton(i, j);

    if (controller.isWin()) {
        message << "Вы нашли все мины! Все " + to_string(MINES);
        controller.end_of_game = true;
        QMessageBox::information(this, "Победа",
                                 QString::fromStdString(message.str()));
    }
}

void MainWindow::handleRightClick(int r, int c) {
    if (controller.end_of_game)
        return;
    controller.toggleFlag(r, c);
    updateButton(r, c);
}

void MainWindow::updateButton(int r, int c) {
    const Cell &cell = field.cell(r, c);
    QPushButton *btn = buttons[r][c];

    if (cell.open) {
        btn -> setEnabled(false);
        if (cell.mine)
            btn -> setText("💣");
        else if (cell.around > 0)
            btn -> setText(QString::number(cell.around));
    } else {
        btn -> setText(cell.flag ? "🚩" : "");
    }
}
