#include "game.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>

Game2048::Game2048() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    reset();
}

void Game2048::reset() {
    score_ = 0;
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            board_[r][c] = 0;
    addRandomTile();
    addRandomTile();
}

int Game2048::getCell(int row, int col) const {
    return board_[row][col];
}

int Game2048::getScore() const {
    return score_;
}

void Game2048::setCell(int row, int col, int value) {
    board_[row][col] = value;
}

void Game2048::setBoard(const int board[4][4]) {
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            board_[r][c] = board[r][c];
}

// 随机空格放 2（90%）或 4（10%）
void Game2048::addRandomTile() {
    int emptyCells[SIZE * SIZE][2];
    int count = 0;
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            if (board_[r][c] == 0) {
                emptyCells[count][0] = r;
                emptyCells[count][1] = c;
                count++;
            }
    if (count == 0) return;

    int idx = std::rand() % count;
    board_[emptyCells[idx][0]][emptyCells[idx][1]] = (std::rand() % 10 == 0) ? 4 : 2;
}

void Game2048::transpose() {
    for (int r = 0; r < SIZE; r++)
        for (int c = r + 1; c < SIZE; c++)
            std::swap(board_[r][c], board_[c][r]);
}

void Game2048::reverseRows() {
    for (int r = 0; r < SIZE; r++)
        std::reverse(board_[r], board_[r] + SIZE);
}

// 每行：去空格 -> 合并相邻相同 -> 再去空格
bool Game2048::slideLeft() {
    bool changed = false;
    for (int r = 0; r < SIZE; r++) {
        int temp[SIZE] = {0};
        int pos = 0;
        for (int c = 0; c < SIZE; c++)
            if (board_[r][c] != 0) temp[pos++] = board_[r][c];

        for (int c = 0; c < SIZE - 1; c++)
            if (temp[c] != 0 && temp[c] == temp[c + 1]) {
                temp[c] *= 2;
                score_ += temp[c];
                temp[c + 1] = 0;
                changed = true;
            }

        int result[SIZE] = {0};
        pos = 0;
        for (int c = 0; c < SIZE; c++)
            if (temp[c] != 0) result[pos++] = temp[c];

        for (int c = 0; c < SIZE; c++)
            if (board_[r][c] != result[c]) {
                changed = true;
                board_[r][c] = result[c];
            }
    }
    return changed;
}

bool Game2048::moveLeft() {
    bool changed = slideLeft();
    if (changed) addRandomTile();
    return changed;
}

bool Game2048::moveRight() {
    reverseRows();
    bool changed = slideLeft();
    reverseRows();
    if (changed) addRandomTile();
    return changed;
}

bool Game2048::moveUp() {
    transpose();
    bool changed = slideLeft();
    transpose();
    if (changed) addRandomTile();
    return changed;
}

bool Game2048::moveDown() {
    transpose();
    reverseRows();
    bool changed = slideLeft();
    reverseRows();
    transpose();
    if (changed) addRandomTile();
    return changed;
}

bool Game2048::hasEmptyCell() const {
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            if (board_[r][c] == 0) return true;
    return false;
}

bool Game2048::canMerge() const {
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE - 1; c++)
            if (board_[r][c] != 0 && board_[r][c] == board_[r][c + 1])
                return true;
    for (int c = 0; c < SIZE; c++)
        for (int r = 0; r < SIZE - 1; r++)
            if (board_[r][c] != 0 && board_[r][c] == board_[r + 1][c])
                return true;
    return false;
}

bool Game2048::isGameOver() const {
    return !hasEmptyCell() && !canMerge();
}

bool Game2048::hasWon() const {
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            if (board_[r][c] >= WIN_TILE)
                return true;
    return false;
}
